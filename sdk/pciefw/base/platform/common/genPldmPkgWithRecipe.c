/***************************************************************************
 *                                                                         *
 *  (c) 2024 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  genPldmPkgWithRecipe.c
 *          Title:  Extension of genFwImageWithPldm for PLDM package
 *                  generation with an ini recipe.
 *     Programmer:  Rick Huang
 *  Creation Date:  Aug 08, 2024
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/02/24  RH   DCSG01808569: Fixed PLDM package header generated with an
 *                               ini recipe, which lacks the FwDownStreamDevIdArea
 *  09/26/24  RH   DCSG01803545: Fixed PLDM package header parsing to account
 *                               for the FwDownStreamDevIdArea
 *  09/19/24  RH   DCSG01801708: Fixed compilation errors/warnings observed
 *                               with gcc versions 7.1.0 and 12.4.0.
 *  08/22/24  RH   DCSG01780713: Fixed recipe-based PLDM package generation
 *                               when running on Linux.
 *  08/08/24  RH   DCSG01768112: Add support for multi-switch pldm packages
 *
 *
 * Description
 * ------------
 * This file is an extension of (and included in) genFwImageWithPldm.c.
 * It implements APIs that supports:
 * - generate pldm pkg per ini recipe
 * - parse/display ini recipe file
 * - parse/display pldm pkg file
 *
 *-------------------------------------------------------------------------
 */

#include <stdint.h>
#include <unistd.h>     /* access() */
#include <sys/stat.h>   /* struct stat */
#include <fcntl.h>      /* off_t */
#include <ctype.h>      /* isspace(), isdigit() */
#include <errno.h>

#define MAX_DEVICES                 8   /* match bit size of ApplicableComponents */
#define MAX_PLDM_HDR_LEN            (MAX_DEVICES * 256)
#define MAX_COMP_IMGS               (MAX_DEVICES)
#define MAX_DOWNSTREAM_DEVICES      0

#define MAX_DESC_STR_LEN            256
#define MAX_FILE_PATH_PREFIX_LEN    256
#define MAX_FILE_PATH_LEN           256
#define MAX_FILE_PATH_TOTAL_LEN     (MAX_FILE_PATH_PREFIX_LEN + MAX_FILE_PATH_LEN)

#define TEMP_FILE_NAME              "compimgs.tmp"

char prefix[MAX_FILE_PATH_PREFIX_LEN] = {0};

typedef struct _PLDM_FW_DEV_ID_REC_WI_VDD
{
    PLDM_FW_DEV_ID_REC  StdRec;                     /* standard portion of the record */
    VEN_DEF_DESCRIPTOR  VenDefDesc;                 /* vendor defined descriptor */
} PLDM_FW_DEV_ID_REC_WI_VDD, *PTR_PLDM_FW_DEV_ID_REC_WI_VDD;

typedef struct _PLDM_COMP_IMG {
    U16                 ImgIdx;
    U16                 InstanceId;
    int                 LocOffset; /* in the eventual PLDM pkg */
    int                 FileSize;
    char                FileName[MAX_FILE_PATH_TOTAL_LEN];
} PLDM_COMP_IMG, *PTR_PLDM_COMP_IMG;

typedef struct _PLDM_PKG_PARAMS {
    U16                 VenId;
    U16                 DevId;
    U16                 SsVenId;
    U16                 SsDevId;
    U16                 Rsvd;
    U16                 PkgVerLen;
    char                PkgVer[PLDM_MAX_PACKAGE_VER_LEN];
    char                Desc[MAX_DESC_STR_LEN];
    int                 PldmHdrLen; /* in the eventual PLDM pkg */
    int                 ImgCount;
    PLDM_COMP_IMG       ImgList[MAX_COMP_IMGS];
} PLDM_PKG_PARAMS, *PTR_PLDM_PKG_PARAMS;

enum bcmretval {
    BCMRETVAL_SUCCESS = 0,

    /* Generic failure error */
    BCMRETVAL_FAILURE = -1,

    /* Parameter validation errors */
    BCMRETVAL_INVALID_PARAMETER = -16,
    BCMRETVAL_INVALID_SYNTAX = -30,

    /* Data validation errors */
    BCMRETVAL_UNEXPECTED_DATA = -70,

    /* File errors */
    BCMRETVAL_FILE_ACCESS_FAILURE = -100,
    BCMRETVAL_FILE_OPEN_FAILURE = -101,
    BCMRETVAL_FILE_SEEK_FAILURE = -102,
    BCMRETVAL_FILE_READ_FAILURE = -103,
    BCMRETVAL_FILE_WRITE_FAILURE = -104,
    BCMRETVAL_FILE_SIZE_ERROR = -109,
};


/****************************************************/
/* Truncates all white-space chars off end of 'str' */
/****************************************************/
static char* truncsp(char* str)
{
    size_t i, len;

    if (str != NULL) {
        i = len = strlen(str);
        while (i && isspace((unsigned char)str[i - 1]))
            i--;
        if (i != len)
            str[i] = 0; /* truncate */
    }
    return(str);
}

/****************************************************************************/
/* Returns the length of the file in 'filename'                             */
/* or -1 if the file doesn't exist                                          */
/****************************************************************************/
static int flength(const char *filename)
{
    struct stat st;

    if (access(filename, 0) == -1)
        return(-1);

    if (stat(filename, &st) != 0)
        return(-1);

    return (int)(st.st_size);
}

char* parse_value(char* line, const char* key)
{
    char str[256] = {0};
    static char value[256] = {0};

    sprintf(str, "%s = Text,\"%%255[^\"]\"", key);
    if ((sscanf(line, str, value)) == 1)
        return value;

    sprintf(str, "%s = \"%%255[^\"]\"", key);
    if ((sscanf(line, str, value)) == 1)
        return value;

    sprintf(str, "%s = %%[^\t\n\"]\"", key);
    if (sscanf(line, str, value) == 1)
        return value;

    return NULL;
}

#ifndef __CYGWIN__
char *strlwr(char *s)
{
    char *p = s;
    for(; *s; s++) {
        *s = tolower(*s);
    }
    return p;
}
#endif

char* parse_ivalue(char* line, const char* key)
{
    char* value;
    char keylwr[256];

    if ((value = parse_value(line, key)) != NULL)
        return value;
    snprintf(keylwr, sizeof(keylwr) - 1, "%s", key);
    strlwr(keylwr);
    return parse_value(line, keylwr);
}

int parse_section(char* section, PLDM_COMP_IMG* img, FILE* fp)
{
    char*       p;
    char*       v;
    long        pos;
    char        str[1024];
    char        type_str[128] = ""; /* section type name string */
    static int  section_idx = 0;

    memset(img, 0, sizeof(*img));

    if (sscanf(section, "[%[^]]]", type_str) != 1)
        return BCMRETVAL_INVALID_SYNTAX;

    if (strcmp(type_str, "ComponentImage") != 0)
        return BCMRETVAL_INVALID_PARAMETER;

    while (!feof(fp)) {
        if ((pos = ftell(fp)) < 0)
            return BCMRETVAL_FILE_SEEK_FAILURE;
        if (!fgets(str, sizeof(str) - 1, fp))
            break;
        truncsp(str);
        p = str;
        while (*p && *p <= ' ') p++;
        if (*p == 0 || *p == ';' || *p == '#')
            continue;
        if (*p == '[') {    /* A new section indicates the end of the current section */
            if (fseek(fp, pos, SEEK_SET) != 0)
                return BCMRETVAL_FILE_SEEK_FAILURE;
            break;
        }
        if ((v = parse_ivalue(p, "InstanceId")) != NULL) {
            img->InstanceId = (U16)strtoul(v, NULL, 16);
            continue;
        }
        if ((v = parse_ivalue(p, "File")) != NULL) {
            if (flength(v) >= 0)
                strncpy(img->FileName, v, sizeof(img->FileName));
            else {
                char path[MAX_FILE_PATH_TOTAL_LEN];
                snprintf(path, sizeof(path) - 1, "%s%s", prefix[0] != 0 ? prefix : "", v);
                strncpy(img->FileName, path, sizeof(img->FileName));
            }
            img->FileSize = flength(img->FileName);
            if (img->FileSize <= 0)
                return BCMRETVAL_FILE_SIZE_ERROR;
            continue;
        }
        printf("!WARNING: Unrecognized recipe line: '%s' in section: %s\n", p, section);
    }
    img->ImgIdx = section_idx++;
    return BCMRETVAL_SUCCESS;
}

int parse_recipe(const char* fname, PLDM_PKG_PARAMS* pkg_params)
{
    char*   p;
    char*   v;
    char    str[1024];
    FILE*   fp;
    int     result;
    int     img_cnt = 0;

    if ((fp = fopen(fname, "r")) == NULL) { 
        perror(fname);
        return BCMRETVAL_FILE_OPEN_FAILURE;
    }

    memset(pkg_params, 0, sizeof(PLDM_PKG_PARAMS));

    /* Parse the initial (global) section: */
    while (!feof(fp)) {
        if (!fgets(str, sizeof(str) - 1, fp))
            break;
        truncsp(str);
        p = str;
        while (*p && *p <= ' ') p++;
        if (*p == 0 || *p == ';' || *p == '#')
            continue;
        if (*p == '[')  /* A new section indicates the end of the global section */
            break;
        if ((v = parse_ivalue(p, "Desc")) != NULL
            || (v = parse_ivalue(p, "Description")) != NULL) {
            strncpy(pkg_params->Desc, v, sizeof(pkg_params->Desc));
            continue;
        }
        if ((v = parse_ivalue(p, "Ver")) != NULL
            || (v = parse_ivalue(p, "Version")) != NULL) {
            if (strlen(v) > 0 && strlen(v) <= sizeof(pkg_params->PkgVer)) {
                pkg_params->PkgVerLen = strlen(v);
                strncpy(pkg_params->PkgVer, v, pkg_params->PkgVerLen);
            }
            continue;
        }
        /* The Prefix field is optional */
        if ((v = parse_ivalue(p, "Prefix")) != NULL) {
            strncpy(prefix, v, sizeof(prefix));
            continue;
        }
        if ((v = parse_ivalue(p, "VenId")) != NULL) {
            pkg_params->VenId = (U16)strtoul(v, NULL, 16);
            continue;
        }
        if ((v = parse_ivalue(p, "DevId")) != NULL) {
            pkg_params->DevId = (U16)strtoul(v, NULL, 16);
            continue;
        }
        if ((v = parse_ivalue(p, "SubVen")) != NULL) {
            pkg_params->SsVenId = (U16)strtoul(v, NULL, 16);
            continue;
        }
        if ((v = parse_ivalue(p, "SubSys")) != NULL) {
            pkg_params->SsDevId = (U16)strtoul(v, NULL, 16);
            continue;
        }
        printf("!WARNING: Unrecognized recipe (%s) line: '%s'\n", fname, p);
    }
 
    /* Parse the sections: */
    do {
        truncsp(str);
        p = str;
        while (*p && *p <= ' ') p++;
        if (*p == '[') {
            PLDM_COMP_IMG img;

            if ((result = parse_section(p, &img, fp)) < 0) {
                fclose(fp);
                printf("!ERROR %d parsing section: %s from %s\n", result, p, fname);
                return result;
            }

            if (img_cnt >= MAX_COMP_IMGS) {
                fclose(fp);
                printf("!ERROR num sections exceeds limit (%d)\n", MAX_COMP_IMGS);
                return BCMRETVAL_UNEXPECTED_DATA;
            }
            pkg_params->ImgList[img_cnt++] = img;
        }
    } while (fgets(str, sizeof(str) - 1, fp));

    pkg_params->ImgCount = img_cnt;
    fclose(fp);
    return img_cnt;
}

static void show_recipe(PLDM_PKG_PARAMS *pPkg)
{
    PLDM_COMP_IMG *pImg;

    if (pPkg == NULL)
        return;

    printf("----------------------------------------------------------------\n");
    printf("pkg description: %s\n", pPkg->Desc);
    printf("pkg version: %s\n", pPkg->PkgVer);
    printf("       Vendor ID: 0x%04x\n", pPkg->VenId);
    printf("       Device ID: 0x%04x\n", pPkg->DevId);
    printf("SubSys Vendor ID: 0x%04x\n", pPkg->SsVenId);
    printf("SubSys Device ID: 0x%04x\n", pPkg->SsDevId);
    printf("\n---- Component Image Count: %u ----\n", pPkg->ImgCount);
    for (int idx = 0; idx < pPkg->ImgCount; idx++)
    {
        pImg = &pPkg->ImgList[idx];
        printf("CompImg[%u] Instance ID: %u\n", pImg->ImgIdx, pImg->InstanceId);
        printf("             File Size: %u\n", pImg->FileSize);
        printf("             File Path: %s\n", pImg->FileName);
    }
    printf("----------------------------------------------------------------\n\n");
}

/**
 * @Name:                 displayIniRecipe()
 *
 * @Description:          This function parses and displays an ini recipe file.
 *
 * @param PtrIniFile      Pointer to ini file name string.
 *
 * @return void
 *
 *****************************************************************************/
void displayIniRecipe(char *PtrIniFile)
{
    int                     ret;
    PLDM_PKG_PARAMS         pkg;

    if (PtrIniFile == NULL)
        return;

    ret = parse_recipe(PtrIniFile, &pkg);
    if (ret < 1)
        ERR_EXIT(1, "\ndisplayIniRecipe: no valid component image found (%d)!\n", ret);

    printf("Done parsing %s recipe\n", PtrIniFile);
    show_recipe(&pkg);
    return;
}

static int append_data(U8 *dst, int dst_size, int *dst_offset,
                       U8 *src, int src_size, char *src_name)
{
    if (src_size > dst_size - *dst_offset) {
        printf("append_data: insufficient space to append %s\n", src_name);
        return -1;
    }

    if (dst == NULL) {
        printf("append_data: NULL dst\n");
        return -1;
    }

    if (src == NULL) {
        printf("append_data: NULL src (%s)\n", src_name);
        return -1;
    }

    memcpy(&dst[*dst_offset], src, src_size);
    *dst_offset += src_size;
    return 0;
}

static int calculate_pldm_hdr_len(PLDM_PKG_PARAMS *pPkg)
{
    int len = 0;

    len += sizeof(PLDM_PGK_HDR_INFO);
    len += sizeof(U8);      /* device ID rec cnt */
    len += sizeof(PLDM_FW_DEV_ID_REC_WI_VDD) * pPkg->ImgCount;
    len += sizeof(U8);      /* downstream device ID rec cnt */
    len += sizeof(U16);     /* comp img cnt */
    len += sizeof(PLDM_COMP_IMG_INFO) * pPkg->ImgCount;
    len += sizeof(U32);     /* hdr checksum */

    return len;
}

static void calculate_comp_loc_offset(PLDM_PKG_PARAMS *pPkg)
{
    pPkg->ImgList[0].LocOffset = pPkg->PldmHdrLen;
    for (int idx = 1; idx < pPkg->ImgCount; idx++) {
        pPkg->ImgList[idx].LocOffset = pPkg->ImgList[idx - 1].LocOffset +
                                       pPkg->ImgList[idx - 1].FileSize;
    }
}

static int concatCompImgs(PLDM_PKG_PARAMS *pPkg, char *tmpFile)
{
    int             idx;
    PLDM_COMP_IMG   *img;
    FILE            *fpImg = NULL;
    FILE            *fpTmp = NULL;
    int             cpLen, totalCpLen, remLen;
    int             rBytes, wBytes;
    char            buf[BUFF_SIZE];
    int             ret = BCMRETVAL_SUCCESS;

    if (pPkg == NULL || tmpFile == NULL)
        return BCMRETVAL_FAILURE;

    if ((fpTmp = fopen(tmpFile, "wb")) == NULL) {
        perror(tmpFile);
        ret = BCMRETVAL_FILE_OPEN_FAILURE;
        goto DoneConcat;
    }

    for (idx = 0; idx < pPkg->ImgCount; idx++) {
        img = &pPkg->ImgList[idx];
        if ((fpImg = fopen(img->FileName, "rb+")) == NULL) {
            perror(img->FileName);
            ret = BCMRETVAL_FILE_OPEN_FAILURE;
            goto DoneConcat;
        }

        remLen = img->FileSize;
        totalCpLen = 0;

        while (remLen > 0) {
            cpLen = (remLen < BUFF_SIZE) ? remLen : BUFF_SIZE;

            rBytes = fread(buf, 1, cpLen, fpImg);
            if (rBytes != cpLen) {
                printf("concat CompImg[%d]: failed to read from %s\n",
                       idx, (const char *)img->FileName);
                ret = BCMRETVAL_FILE_READ_FAILURE;
                goto DoneConcat;
            }

            wBytes = fwrite(buf, 1, cpLen, fpTmp);
            if (wBytes != cpLen) {
                printf("concat CompImg[%d]: failed to write to %s\n",
                       idx, tmpFile);
                ret = BCMRETVAL_FILE_WRITE_FAILURE;
                goto DoneConcat;
            }

            remLen -= cpLen;
            totalCpLen += cpLen;
        }

        fclose(fpImg);
        fpImg = NULL;

        if (totalCpLen != img->FileSize) {
            printf("concat CompImg[%d]: concat len (%d) != file size (%d)\n",
                   idx, totalCpLen, img->FileSize);
            ret = BCMRETVAL_FAILURE;
            goto DoneConcat;
        }
        /* printf("concat CompImg[%d]: concat %d bytes, file size %d\n", idx, totalCpLen, img->FileSize); */
    }

DoneConcat:
    if (fpImg)
        fclose(fpImg);
    if (fpTmp)
        fclose(fpTmp);
    return ret;
}


/**
 * @Name:                 isoTimeZoneStr()
 *
 * @Description:          This function returs the ISO timezone string based on the zone value.
 *
 * @param zone            timezone value
 * @param str             pointer to the string
 * @param maxlen          max length of the string
 *
 * @return str            ISO timezone string
 *
 *****************************************************************************/
static char* isoTimeZoneStr(int16_t zone, char *str, size_t maxlen)
{
    int16_t tz = zone;

    if (tz == 0)
        return "Z";

    if (tz == -1)
        return "?";

    if (tz < 0)
        tz = -tz;

    snprintf(str, maxlen, "%c%02u:%02u",
             zone < 0 ? '-' : '+',
             tz / 60, tz % 60);
    return str;
}

/**
 * @Name:                 displayPldmHdr()
 *
 * @Description:          This function reads a PLDM firmware package and attempts
 *                        to parse and display the PLDM header.
 *
 * @param PtrPldmFile     Pointer to PLDM package file name string.
 *
 * @return void
 *
 *****************************************************************************/
void displayPldmHdr(char *PtrPldmFile)
{
    int                     idx, jdx;
    FILE                    *ptrFile;
    PLDM_PGK_HDR_INFO       pldmHdrInfo;
    U8                      pldmHdrFound = 0;
    int                     hdrSize = 0;
    U16                     hdrVer = 0;
    uint8                   buf[MAX_PLDM_HDR_LEN];
    const uint8             *p = buf;
    const PLDM_PGK_HDR_INFO *pHdrInfo;
    UTC_TIME                *ts;
    char                    tz[64];

    U8                      devIdRecCnt;
    const PLDM_FW_DEV_ID_REC *devIdRec;
    U8                      dsDevIdRecCnt;
    U16                     compImgCnt;
    const PLDM_COMP_IMG_INFO *compImgInfo;
    U32                     pldmHdrChksum;

    printf("Parsing %s\n", PtrPldmFile);
    /* open file to parse */
    ptrFile = fopen((char *)PtrPldmFile, "r");
    if (ptrFile == NULL)
        ERR_EXIT_USAGE(1, "\nPldmGenTool: Failed to open file to parse (%s)\n", PtrPldmFile);

    if (fscanf(ptrFile,"%s", (char *)(&pldmHdrInfo)) == 1)
    {
        fclose(ptrFile);

        if (memcmp(&pldmHdrInfo.PackageHeaderIdentifier, pldmHdrId_v1p0, PLDM_FW_HEADER_LEN) == 0)
            hdrVer = PLDM_FW_UP_VER_100;
        else if (memcmp(&pldmHdrInfo.PackageHeaderIdentifier, pldmHdrId_v1p1, PLDM_FW_HEADER_LEN) == 0)
            hdrVer = PLDM_FW_UP_VER_110;
        else
        {
            printf("\nPldmGenTool: Found unsupported package header ID:\n");
            for (idx = 0; idx < PLDM_FW_HEADER_LEN; idx++)
                printf("%02X", pldmHdrInfo.PackageHeaderIdentifier.UUIDValue[idx]);
            return;
        }

        hdrSize = pldmHdrInfo.PackageHeaderSize;
        if ((hdrVer == PLDM_FW_UP_VER_100 && hdrSize < (sizeof(PLDM_FW_PKG_HDR) - sizeof(dsDevIdRecCnt))) ||
            (hdrVer == PLDM_FW_UP_VER_110 && hdrSize < sizeof(PLDM_FW_PKG_HDR)) ||
            (hdrSize > MAX_PLDM_HDR_LEN))
        {
            printf("\nPldmGenTool: PLDM header size (%u) is invalid for version %s\n",
                   hdrSize, (hdrVer == PLDM_FW_UP_VER_100) ? "1.0.0" : "1.1.0");
            return;
        }

        ptrFile = fopen((char *)PtrPldmFile, "r");
        fseek(ptrFile, 0, SEEK_SET);
        if (fread(buf, sizeof(uint8), hdrSize, ptrFile) == hdrSize)
        {
            pldmHdrFound = PLDM_TRUE;
            printf("Valid PLDM header ID found, header size: %u bytes\n", pldmHdrInfo.PackageHeaderSize);
        }
    }

    fclose(ptrFile);
    if (pldmHdrFound != PLDM_TRUE)
        ERR_EXIT(1, "\nPldmGenTool: Unable to find valid PLDM header in the file to parse (%s)\n", PtrPldmFile);

    /* parse PKG Header Info */
    pHdrInfo = (const PLDM_PGK_HDR_INFO *)buf;
    printf("\n----------------------------------------------------------------\n");
    printf("%24s : format revision %u\n", "PLDM FW Update Package",
            pHdrInfo->PackageHeaderFormatRevision);
    printf("%24s : ", "Package Header ID");
    for (idx = 0; idx < PLDM_FW_HEADER_LEN; idx++)
        printf("%02X", pHdrInfo->PackageHeaderIdentifier.UUIDValue[idx]);
    printf("\n%24s : %.*s\n", "Version String",
            pHdrInfo->PackageVersionStringLength,
            pHdrInfo->PackageVersionString);
    ts = (UTC_TIME *)&pHdrInfo->PackageReleaseDateTime;
    printf("%24s : %04u-%02u-%02u %02u:%02u:%02u%s (resolutions: 0x%02X 0x%02X)\n", "Timestamp",
            ts->Year, ts->Month, ts->Day, ts->Hour, ts->Minute, ts->Seconds,
            isoTimeZoneStr(ts->UTCOffset, tz, sizeof(tz) - 1),
            ts->TimeResolution, ts->UTCResolution);
    p = buf + sizeof(*pHdrInfo);

    /* parse Device ID Records */
    printf("\n----------------------------------------------------------------\n");
    devIdRecCnt = *(U8 *)p;
    printf("%24s : %u\n", "Num Device IDs", devIdRecCnt);
    p += sizeof(devIdRecCnt);
    for (idx = 0; idx < devIdRecCnt; idx++)
    {
        devIdRec = (const PLDM_FW_DEV_ID_REC*)p;
        printf("-------------------------------\n");
        printf("Device ID Record #%u\n", idx + 1);
        printf("%24s : %u\n", "Descriptors", devIdRec->DescriptorCount);
        printf("%24s : %01X\n", "ContCompUpAfterFail", devIdRec->ContCompupdateAfterFail);
        printf("%24s : %02X\n", "Applicable Components", devIdRec->ApplicableComponents);
        printf("%24s : %.*s\n", "Image Set Version",
               devIdRec->ComponentImageSetVersionStringLength,
               devIdRec->ComponentImageSetVersionString);
        printf("%24s : %04X\n", "Initial Desc Type", devIdRec->InitialDesc.DescriptorType);
        printf("%24s : %04X\n", "Leng", devIdRec->InitialDesc.DescriptorLength);
        printf("%24s : %04X\n", "Data", devIdRec->InitialDesc.DescriptorData);
        for (jdx = 0; jdx < 3; jdx++)
        {
            printf("%16s[%d] Type : %04X\n", "Additional Desc", jdx,
                    devIdRec->AdditionalDesc[jdx].DescriptorType);
            printf("%24s : %04X\n", "Leng",
                    devIdRec->AdditionalDesc[jdx].DescriptorLength);
            printf("%24s : %04X\n", "Data",
                    devIdRec->AdditionalDesc[jdx].DescriptorData);
        }

        if (devIdRec->RecordLength == sizeof(PLDM_FW_DEV_ID_REC) + sizeof(VEN_DEF_DESCRIPTOR))
        {
            /* Vendor Defined ID present */
            VEN_DEF_DESCRIPTOR *vdDesc =
                (VEN_DEF_DESCRIPTOR *)(p + sizeof(PLDM_FW_DEV_ID_REC));
            printf("%24s : %04X\n", "Vendor Defined Desc Type", vdDesc->DescriptorType);
            printf("%24s : %04X\n", "Leng", vdDesc->DescriptorLength);
            printf("%24s : %04X\n", "TitleStrType", vdDesc->VendorDefinedDescriptorTitleStringType);
            printf("%24s : %04X\n", "TitleStrLen", vdDesc->VendorDefinedDescriptorTitleStringLength);
            printf("%24s : %.*s\n", "TitleStr", vdDesc->VendorDefinedDescriptorTitleStringLength,
                   vdDesc->VendorDefinedDescriptorTitleString);
            printf("%24s : %04X\n", "Data", vdDesc->VendorDefinedDescriptorData);
        }

        p += devIdRec->RecordLength;
    }

    /* parse FwDownStreamDevIdArea if formatRev is 2 or above */
    if (pHdrInfo->PackageHeaderFormatRevision >= 2)
    {
        printf("\n----------------------------------------------------------------\n");
        dsDevIdRecCnt = *(U8 *)p;
        printf("%24s : %u\n", "Num Downstream Dev IDs", dsDevIdRecCnt);
        p += sizeof(dsDevIdRecCnt);
        if (dsDevIdRecCnt > 0)
        {
            printf("\nPldmGenTool: no support for Downstream Device ID Records yet!\n");
            return;
        }
    }

    /* parse Component Image Info */
    printf("\n----------------------------------------------------------------\n");
    compImgCnt = *(U16 *)p;
    printf("%24s : %u\n", "Num Component Images", compImgCnt);
    p += sizeof(compImgCnt);
    for (idx = 0; idx < compImgCnt; idx++)
    {
        compImgInfo = (const PLDM_COMP_IMG_INFO *)p;
        printf("-------------------------------\n");
        printf("Component #%u\n", idx + 1);
        printf("%24s : %u\n", "Classification", compImgInfo->ComponentClassification);
        printf("%24s : %u\n", "Identifier", compImgInfo->ComponentIdentifier);
        printf("%24s : %08X\n", "Comparison Stamp", compImgInfo->ComponentComparisonStamp);
        printf("%24s : %01hX\n", "ForceUpdate", compImgInfo->ForceUpdate);
        printf("%24s : %01hX\n", "UseCompCompareStamp", compImgInfo->UseCompCompareStamp);
        printf("%24s : %04hX\n", "Requested Activation",
               compImgInfo->RequestedComponentActivationMethod);
        printf("%24s : %u bytes\n", "Location", compImgInfo->ComponentLocationOffset);
        printf("%24s : %u bytes\n", "Size", compImgInfo->ComponentSize);
        printf("%24s : %.*s\n", "Version", compImgInfo->ComponentVersionStringLength,
               compImgInfo->ComponentVersionString);

        p += sizeof(PLDM_COMP_IMG_INFO);
    }

    pldmHdrChksum = *(U32 *)p;
    printf("\n----------------------------------------------------------------\n");
    printf("%24s : %08X\n", "Header Checksum", pldmHdrChksum);
    return;
}


/**
 * @Name:                 genPldmPkgPerIni()
 *
 * @Description:          This function generates a PLDM package based on the input
 *                        ini recipe file.
 *
 * @param PtrIniFile      Pointer to ini file name string.
 *
 * @return void
 *
 *****************************************************************************/
void genPldmPkgPerIni(char *PtrIniFile, char *PtrOpFile)
{
    int                         ret, idx;
    PLDM_PKG_PARAMS             pkg;
    UTC_TIME                    time;
    char                        tmpFile[32];

    int                         pldmHdrOffset = 0;
    U8                          pldmHdr[MAX_PLDM_HDR_LEN];
    PLDM_PGK_HDR_INFO           pldmHdrInfo;
    U8                          devIdRecCnt;
    PLDM_FW_DEV_ID_REC_WI_VDD   devIdRec;
    U8                          dsDevIdRecCnt;
    U16                         compImgCnt;
    PLDM_COMP_IMG_INFO          compImgInfo;
    U32                         pldmHdrChksum;

    if (PtrIniFile == NULL || PtrOpFile == NULL)
        return;

    /* Parse recipe */
    ret = parse_recipe(PtrIniFile, &pkg);
    if (ret < 1)
        ERR_EXIT(1, "\ngenPldmPkgPerIni: no valid component image found (%d)!\n", ret);

    printf("Done parsing %s\n", PtrIniFile);
    show_recipe(&pkg);

    /* Validate recipe */
    if (pkg.ImgCount > MAX_DEVICES) {
        printf("genPldmPkgPerIni: exceeded number of supported Component Images (%d > %d)\n",
                pkg.ImgCount, MAX_DEVICES);
        exit(1);
    }

    pkg.PldmHdrLen = calculate_pldm_hdr_len(&pkg);
    if (pkg.PldmHdrLen > MAX_PLDM_HDR_LEN) {
        printf("genPldmPkgPerIni: exceeded number of supported Component Images (%d > %d)\n",
                pkg.PldmHdrLen, MAX_PLDM_HDR_LEN);
        exit(1);
    }

    /* calculate component location offsets */
    calculate_comp_loc_offset(&pkg);

    /* PLDM package generation */
    memset(&pldmHdr, 0, sizeof(pldmHdr));

    /* Fill PLDM Header Info */
    memcpy(&pldmHdrInfo.PackageHeaderIdentifier, pldmHdrId_v1p1, PLDM_FW_HEADER_LEN);
    pldmHdrInfo.PackageHeaderFormatRevision = 0x02;
    pldmHdrInfo.PackageHeaderSize = pkg.PldmHdrLen;
    memset(&time, 0, sizeof(time));
    getFwBuildTime(&time);
    memcpy((void *)&pldmHdrInfo.PackageReleaseDateTime, (const void *)&time, sizeof(UTC_TIME));

    pldmHdrInfo.ComponentBitmapBitLength = 8;
    pldmHdrInfo.PackageVersionStringType = PLDM_STR_ASCII;
    pldmHdrInfo.PackageVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
    /* if not provided by recipe, pull version str from 1st component image */
    if (pkg.PkgVerLen == 0)
        getVersionInfo((U8 *)pkg.PkgVer, &pkg.PkgVerLen, pkg.ImgList[0].FileName);
    strncpy((char *)pldmHdrInfo.PackageVersionString, (char *)pkg.PkgVer, pkg.PkgVerLen);

    if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                    (U8 *)(&pldmHdrInfo), sizeof(pldmHdrInfo), "pldmHdrInfo"))
        exit(1);

    /* Fill Device ID Records */
    devIdRecCnt = pkg.ImgCount;
    if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                    (U8 *)(&devIdRecCnt), sizeof(devIdRecCnt), "devIdRecCnt"))
        exit(1);

    for (idx = 0; idx < devIdRecCnt; idx++) {
        memset(&devIdRec, 0, sizeof(devIdRec));
        devIdRec.StdRec.RecordLength = sizeof(devIdRec);
        devIdRec.StdRec.DescriptorCount = 5;
        devIdRec.StdRec.ContCompupdateAfterFail = 1;
        devIdRec.StdRec.ComponentImageSetVersionStringType = PLDM_STR_ASCII;
        devIdRec.StdRec.ComponentImageSetVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
        devIdRec.StdRec.FirmwareDevicePackageDataLength = 0;
        devIdRec.StdRec.ApplicableComponents = 1 << idx;
        strncpy((char *)devIdRec.StdRec.ComponentImageSetVersionString, (char *)pkg.PkgVer, pkg.PkgVerLen);

        devIdRec.StdRec.InitialDesc.DescriptorType = PLDM_PCI_VENDOR_ID;
        devIdRec.StdRec.InitialDesc.DescriptorLength = 2;
        devIdRec.StdRec.InitialDesc.DescriptorData = pkg.VenId;
        devIdRec.StdRec.AdditionalDesc[0].DescriptorType = PLDM_PCI_DEVICE_ID;
        devIdRec.StdRec.AdditionalDesc[0].DescriptorLength = 2;
        devIdRec.StdRec.AdditionalDesc[0].DescriptorData = pkg.DevId;
        devIdRec.StdRec.AdditionalDesc[1].DescriptorType = PLDM_PCI_SUBSYSTEM_VENDOR_ID;
        devIdRec.StdRec.AdditionalDesc[1].DescriptorLength = 2;
        devIdRec.StdRec.AdditionalDesc[1].DescriptorData = pkg.SsVenId;
        devIdRec.StdRec.AdditionalDesc[2].DescriptorType = PLDM_PCI_SUBSYSTEM_DEVICE_ID;
        devIdRec.StdRec.AdditionalDesc[2].DescriptorLength = 2;
        devIdRec.StdRec.AdditionalDesc[2].DescriptorData = pkg.SsDevId;

        /* Vendor Defined Descriptor */
        devIdRec.VenDefDesc.DescriptorType = PLDM_VENDOR_DEFINED_ID;
        devIdRec.VenDefDesc.DescriptorLength = PLDM_VDD_TITLE_STR_LEN + 4;
        devIdRec.VenDefDesc.VendorDefinedDescriptorTitleStringType = PLDM_STR_ASCII;
        devIdRec.VenDefDesc.VendorDefinedDescriptorTitleStringLength = PLDM_VDD_TITLE_STR_LEN;
        strcpy(devIdRec.VenDefDesc.VendorDefinedDescriptorTitleString, PLDM_VDD_TITLE_STR);
        devIdRec.VenDefDesc.VendorDefinedDescriptorData = pkg.ImgList[idx].InstanceId;

        if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                        (U8 *)(&devIdRec), sizeof(devIdRec), "devIdRec"))
            exit(1);
    }

    /* Fill Downstream Device ID Area */
    dsDevIdRecCnt = MAX_DOWNSTREAM_DEVICES;
    if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                    (U8 *)(&dsDevIdRecCnt), sizeof(dsDevIdRecCnt), "dsDevIdRecCnt"))
        exit(1);

    /* Fill Component Image Info */
    compImgCnt = pkg.ImgCount;
    if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                    (U8 *)(&compImgCnt), sizeof(compImgCnt), "compImgCnt"))
        exit(1);

    for (idx = 0; idx < compImgCnt; idx++) {
        memset(&compImgInfo, 0, sizeof(compImgInfo));
        compImgInfo.ComponentClassification = PLDM_COMP_CLASSI_SW_BUNDLE;
        compImgInfo.ComponentIdentifier = PLDM_COMP_IDENT;
        compImgInfo.ComponentComparisonStamp = PLDM_COMP_CMP_STAMP_UNUSED;
        compImgInfo.ForceUpdate = PLDM_TRUE;
        compImgInfo.UseCompCompareStamp = 0;
        compImgInfo.RequestedComponentActivationMethod =
            PLDM_AM_SYSTEM_REBOOT | PLDM_AM_DC_POWER_CYCLE | PLDM_AM_AC_POWER_CYCLE;

        compImgInfo.ComponentLocationOffset = pkg.ImgList[idx].LocOffset;
        compImgInfo.ComponentSize = pkg.ImgList[idx].FileSize;
        compImgInfo.ComponentVersionStringType = PLDM_STR_ASCII;
        compImgInfo.ComponentVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
        strncpy((char *)compImgInfo.ComponentVersionString, (char *)pkg.PkgVer, pkg.PkgVerLen);

        if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                        (U8 *)(&compImgInfo), sizeof(compImgInfo), "compImgInfo"))
            exit(1);
    }

    pldmHdrChksum = genPldmCrc32((void*)pldmHdr,
                                 pkg.PldmHdrLen - PLDM_HDR_CHECKSUM_SIZE,
                                 PLDM_HDR_STARTING_CRC_VALUE);
    if (append_data(&pldmHdr[0], sizeof(pldmHdr), &pldmHdrOffset,
                    (U8 *)(&pldmHdrChksum), sizeof(pldmHdrChksum), "pldmHdrChksum"))
        exit(1);

    /* last validation */
    if (pldmHdrOffset != pkg.PldmHdrLen) {
        printf("genPldmPkgPerIni: pldmHdrOffset (%d) doesn't match pkg.PldmHdrLen (%d)\n",
               pldmHdrOffset, pkg.PldmHdrLen);
        exit(1);
    }

    /* concatenate all component images into one temp file */
    sprintf(tmpFile, TEMP_FILE_NAME);
    if (concatCompImgs(&pkg, tmpFile))
        exit(1);

    /* Start adding PLDM header to firmware image */
    if (addPldmHdrToImg((U8 *)tmpFile, (U8 *)PtrOpFile, pldmHdr, pkg.PldmHdrLen))
        printf("genPldmPkgPerIni: Failed to add PLDM header in Firmware Image file\n");

    printf("\n%s file size: %d, PLDM hdr len: %d, Num Component Images: %d\n",
           PtrOpFile, flength(PtrOpFile), pkg.PldmHdrLen, pkg.ImgCount);

    remove(tmpFile);
    return;
}
