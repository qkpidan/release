/***************************************************************************
 *                                                                         *
 *  (c) 2015-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliLists.h
 *          Title:  Generic Linked Lists
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  May 11, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  04/16/21  DC        DCSG00815508:  Add PTR_GEN_LIST, haliGenListForEach()
 *  11/14/16  BP        SCGCQ01205041: Moved from pmgLists.h to haliLists.h
 *  05/11/15  SAN       SCGCQ00843279: Initial version.
 *
 *
 * Description
 * ------------
 *  Generic linked list implementation based on the standard Linux and Windows
 *  kernel-level code approach.
 *
 *-------------------------------------------------------------------------
 */


#if !defined HALI_LISTS_H
#define HALI_LISTS_H




/*****************************************
 * DEFINITIONS
 ****************************************/

/** Generic double-linked list entry */
typedef struct _GEN_LIST_NODE
{
    struct _GEN_LIST_NODE *PtrNext;  /**< Pointer to next list element */
    struct _GEN_LIST_NODE *PtrPrev;  /**< Pointer to previous list element */
} GEN_LIST_NODE, *PTR_GEN_LIST_NODE;

typedef GEN_LIST_NODE           GEN_LIST, *PTR_GEN_LIST;


/**
 * @Name: haliGenListGetEntry()
 *
 * @Description: Returns a pointer to the structure containing a GenList
 *               pointed to in the first parameter.
 *
 * @param PtrGenList (PTR_GEN_LIST_NODE) - A pointer to the GenList member of
 *                                         the desired node's structure.
 * @param Type - The structure type of the pointer to be returned.
 * @param Field - The name of the GenList member of the struct passed in
 *                the Type parameter. The PtrGenList parameter points to a
 *                specific instance of this member.
 *
 * @return A pointer of type *Type pointing to the structure instance that
 *         contains the described PTR_GEN_LIST_NODE.
 *
 * @note Example usage given the following struct:
 *      typedef struct _EXAMPLE_STRUCT
 *      {
 *          U32                     ExampleData;
 *          GEN_LIST_NODE           GenNode;
 *      } EXAMPLE_STRUCT, *PTR_EXAMPLE_STRUCT;
 *  The following statement would return the node using the ptrNext reference:
 *      PTR_EXAMPLE_STRUCT ptrNode;
 *      ptrNode = haliGenListGetEntry( ptrNext, EXAMPLE_STRUCT, GenNode );
 *
 *****************************************************************************/
#define haliGenListGetEntry(PtrGenList,Type,Field)   ((Type *)( \
                                                     (char*)(PtrGenList) - \
                                                     (char*)(&((Type *)0)->Field)))

/**
 * @Name:   haliGenListForEachPrev()
 *
 * @Description: loops through the list (in reverse order).
 *
 * @param PtrNode (PTR_GEN_LIST_NODE) - A pointer to a scratch pad variable.
 * @param PtrList (PTR_GEN_LIST_NODE) - A pointer to the linked list to walk through.
 *
 * @note Example usage:
 *          The following statement would loop through the list
 *          using the ptrNode reference:
 *
 *          PTR_GEN_LIST      ptrList;
 *          PTR_GEN_LIST_NODE ptrNode;
 *
 *          haliGenListForEachPrev(ptrNode, ptrList)
 *          {
 *              ... loop stuff ...
 *          }
 *
 *****************************************************************************/
#define haliGenListForEachPrev(PtrNode, PtrList) \
    for (PtrNode = (PtrList)->PtrPrev; PtrNode != (PtrList); PtrNode = PtrNode->PtrPrev)


/*****************************************
 * FUNCTIONS
 ****************************************/

/**
 *
 * @Name:   haliGenListInit()
 *
 * @Description: Intializes the list
 *
 * @param   PtrList - Pointer to list
 *
 * @note  A list must be initialized before used in other list functions.
 *
 * @note The list is implemented as a generic double-linked list based on the
 *       standard Linux and Windows kernel-level code approach. The last node's
 *       PtrNext and the first node's PtrPrev point back to the PtrList itself.
 *       A PtrList that only points to itself indicates an empty list.
 *       This generic approach allows these functions to work with a variety of
 *       element types in a list, rather than rewriting a linked list
 *       implementation for each structure type.
 *
 *****************************************************************************/
static INLINE void haliGenListInit( GEN_LIST *PtrList )
{
    PtrList->PtrNext = PtrList;
    PtrList->PtrPrev = PtrList;
}


/**
 *
 * @Name:   haliGenListIsEmpty()
 *
 * @Description: Indicates whether a list is currently empty
 *
 * @param   PtrList - Pointer to list
 *
 * @retval TRUE - List is empty.
 * @retval FALSE - List is not empty.
 *
 *****************************************************************************/
static INLINE BOOL haliGenListIsEmpty( GEN_LIST *PtrList )
{
    return (BOOL)(PtrList->PtrNext == PtrList);
}


/**
 *
 * @Name:   haliGenListGetNext()
 *
 * @Description: Provides the next node in the linked list.
 *
 * @param   PtrNode - Pointer to a node in the list. If a pointer to the list
 *                    itself is provided, the first node will be returned.
 *
 * @return The next node in the linked list, or a pointer to the list itself
 *         if this provided node was the final entry.
 *
 *****************************************************************************/
static INLINE PTR_GEN_LIST_NODE haliGenListGetNext( GEN_LIST_NODE *PtrNode )
{
    return PtrNode->PtrNext;
}


/**
 *
 * @Name:   haliGenListGetPrev()
 *
 * @Description: Provides the previous node in the linked list.
 *
 * @param   PtrNode - Pointer to a node in the list. If a pointer to the list
 *                    itself is provided, the last node will be returned.
 *
 * @return The previous node in the linked list, or a pointer to the list
 *         itself if this provided node was the first entry.
 *
 *****************************************************************************/
static INLINE PTR_GEN_LIST_NODE haliGenListGetPrev( GEN_LIST_NODE *PtrNode )
{
    return PtrNode->PtrPrev;
}


/**
 *
 * @Name:   haliGenListIsAfterLastNode()
 *
 * @Description: Indicates whether a given node occurs after the end of the
 *               list. This is equivalent to checking "Node == NULL" for
 *               classic linked list implementations and is used as a
 *               termination condition on list iteration.
 *
 * @param   PtrList - Pointer to list
 * @param   PtrNode - Pointer to the node to check
 *
 * @retval TRUE - Node pointer points after the final element of the list.
 * @retval FALSE - Node pointer occurs within the list.
 *
 *****************************************************************************/
static INLINE BOOL haliGenListIsAfterLastNode( GEN_LIST *PtrList, GEN_LIST_NODE *PtrNode )
{
    return (BOOL)(PtrNode == PtrList);
}


/**
 *
 * @Name:   haliGenListInsert()
 *
 * @Description: Insert new entry after specified entry
 *
 * @param   PtrPrev - Pointer to the list entry which the new entry should follow
 * @param   PtrNew - Pointer to the new list entry to insert
 *
 *****************************************************************************/
static INLINE void haliGenListInsert( GEN_LIST_NODE *PtrPrev, GEN_LIST_NODE *PtrNew )
{
    PtrNew->PtrNext          = PtrPrev->PtrNext;
    PtrNew->PtrPrev          = PtrPrev;
    PtrPrev->PtrNext         = PtrNew;
    PtrNew->PtrNext->PtrPrev = PtrNew;
}


/**
 *
 * @Name:   haliGenListInsertHead()
 *
 * @Description: Insert new entry at the head of the list
 *
 * @param   PtrList - Pointer to list
 * @param   PtrNew - Pointer to the new list entry to insert
 *
 *****************************************************************************/
static INLINE void haliGenListInsertHead( GEN_LIST *PtrList, GEN_LIST_NODE *PtrNew )
{
    haliGenListInsert( PtrList->PtrNext, PtrNew );
}


/**
 *
 * @Name:   haliGenListInsertTail()
 *
 * @Description: Insert new entry at the end of the list
 *
 * @param   PtrList - Pointer to list
 * @param   PtrNew - Pointer to the new list entry to insert
 *
 *****************************************************************************/
static INLINE void haliGenListInsertTail( GEN_LIST *PtrList, GEN_LIST_NODE *PtrNew )
{
    haliGenListInsert( PtrList->PtrPrev, PtrNew );
}


/**
 *
 * @Name:   haliGenListRemove()
 *
 * @Description: Remove an entry from the list
 *
 * @param   PtrEntry - Pointer to the list entry to remove
 *
 *****************************************************************************/
static INLINE void haliGenListRemove( GEN_LIST_NODE *PtrEntry )
{
    PtrEntry->PtrPrev->PtrNext = PtrEntry->PtrNext;
    PtrEntry->PtrNext->PtrPrev = PtrEntry->PtrPrev;

    // Clear deleted node's pointers to avoid possible issues
    PtrEntry->PtrNext = NULL;
    PtrEntry->PtrPrev = NULL;
}


#endif // !defined HALI_LISTS_H
