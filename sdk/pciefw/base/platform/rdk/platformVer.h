#define PLAT_FW_VERSION_MAJOR  0x04
#define PLAT_FW_VERSIOM_MINOR  0x12
#define PLAT_FW_VERSION_UNIT   0x04
#define PLAT_FW_VERSION_DEV    0x00

#define PLAT_FW_SECURITY_VERSION   0x00

#define BUILD_DATE_STR                  "07/04/2025"
#define BUILD_TIME_STR                  "00:16:51"
#define COMPILER_VENDOR_UNKNOWN         0
#define COMPILER_VENDOR_ARM             1
#define COMPILER_VENDOR_GNU             2
#define COMPILER_VENDOR_GHS             3
#define COMPILER_VENDOR_STR             "ARM"
#define COMPILER_VENDOR                 COMPILER_VENDOR_ARM
#define COMPILER_INFO                   "ARM Compiler 5.06 update 7 (build 960)"
#define COMPILER_VERSION                0x5060960
#define COMPILER_VERSION_MAJOR          (COMPILER_VERSION >> 24 ) & 0xF
#define COMPILER_VERSION_MINOR          (COMPILER_VERSION >> 16)  & 0xFF
#define COMPILER_VERSION_BUILD          (COMPILER_VERSION >> 0)   & 0xFFFF
