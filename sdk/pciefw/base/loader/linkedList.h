/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  linkedList.h
 *          Title:  Header file for generic Linked List handling routines
 *     Programmer:
 *  Creation Date:  September 30, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  09/30/22  JA    DCSG01335161: Initial Version
 *
 * Description
 * ------------
 *
 *  This header file provides a generic implementation of a doubly linked
 *  circular list where the root the first/last nodes point back to the root
 *  node of the tree.  The following terminology is used in this module:
 *  node - a specific entry in the linked list
 *  list - the "head" of the tree.  The first and last nodes will point to
 *         this node.  If the tree is empty, this node will point to itself
 *
 * This file is taken as it is from Aero.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _LINKEDLIST_H
#define _LINKEDLIST_H


/*
 * Define the node entry
 */
typedef struct _LINKED_LIST_NODE
{
    struct _LINKED_LIST_NODE    *PtrNext;     // Private pointers used only from this header file
    struct _LINKED_LIST_NODE    *PtrPrev;     // Private pointers used only from this header file
} LINKED_LIST_NODE, *PTR_LINKED_LIST_NODE;


/**
 *
 * @Name:  linkedListSetup()
 *
 * @Description: Setup a new linked list.
 *
 * @param PtrList - Pointer to the "root" node of the list
 *
 *****************************************************************************/
static INLINE void linkedListSetup( LINKED_LIST_NODE *PtrList )
{
    PtrList->PtrNext = PtrList;
    PtrList->PtrPrev = PtrList;
}


/**
 *
 * @Name:  linkedListIsEmpty()
 *
 * @Description: Check for empty list.
 *
 * @param PtrList - List which needs to be checked
 *
 * @retval TRUE  - List is empty
 * @retval FALSE - List is not empty
 *
 *****************************************************************************/
static INLINE BOOL linkedListIsEmpty( LINKED_LIST_NODE *PtrList )
{
    return (BOOL)(PtrList->PtrNext == PtrList);
}


/**
 *
 * @Name:  linkedListIsPresent()
 *
 * @Description: Check for a node within a list.
 *
 * @param PtrNode - Node to be searched for within the list
 * @param PtrList - List to be searched
 *
 * @retval TRUE  - Node is present in the list
 * @retval FALSE - Node is not present in the list
 *
 *****************************************************************************/
static INLINE BOOL linkedListIsPresent( LINKED_LIST_NODE *PtrNode, LINKED_LIST_NODE *PtrList )
{
    LINKED_LIST_NODE    *PtrTempNode;

    for( PtrTempNode = PtrList->PtrNext; PtrTempNode != PtrList; PtrTempNode = PtrTempNode->PtrNext )
    {
        if( PtrTempNode == PtrNode )
        {
            return TRUE;
        }
    }
    return FALSE;
}


/**
 *
 * @Name:  linkedListAppend()
 *
 * @Description: Add a new linked node at the end of a list.
 *
 * @param PtrNode - Node which needs to be added
 * @param PtrList - List to which the node would be appended
 *
 *****************************************************************************/
static INLINE void linkedListAppend( LINKED_LIST_NODE *PtrNode, LINKED_LIST_NODE *PtrList )
{
    PtrNode->PtrNext = PtrList;
    PtrNode->PtrPrev = PtrList->PtrPrev;
    PtrList->PtrPrev->PtrNext = PtrNode;
    PtrList->PtrPrev = PtrNode;
}


/**
 *
 * @Name:  linkedListPrepend()
 *
 * @Description: Add a new linked node at the beginning of a list.
 *
 * @param PtrNode - Node which needs to be added
 * @param PtrList - List to which the node would be attached at the head
 *
 *****************************************************************************/
static INLINE void linkedListPrepend( LINKED_LIST_NODE *PtrNode, LINKED_LIST_NODE *PtrList )
{
    PtrNode->PtrPrev = PtrList;
    PtrNode->PtrNext = PtrList->PtrNext;
    PtrList->PtrNext->PtrPrev = PtrNode;
    PtrList->PtrNext = PtrNode;
}


/**
 *
 * @Name:  linkedListRemove()
 *
 * @Description: Remove an existing node from the list.
 *
 * @param PtrNode - The node which needs to be removed. Since, this node is a
 *                  doubly linked list node, we do not need a pointer to the
 *                  list itself.
 *
 *****************************************************************************/
static INLINE void linkedListRemove( LINKED_LIST_NODE *PtrNode )
{
    PtrNode->PtrPrev->PtrNext = PtrNode->PtrNext;
    PtrNode->PtrNext->PtrPrev = PtrNode->PtrPrev;
}


/**
 *
 * @Name:  linkedListDetach()
 *
 * @Description: Remove an existing nodes from the list and initialize the node.
 *
 * @param PtrNode - The node which needs to be removed. Since, this node is a
 *                  doubly linked list node, we do not need a pointer to the
 *                  list itself.
 *
 *****************************************************************************/
static INLINE void linkedListDetach( LINKED_LIST_NODE *PtrNode )
{
    linkedListRemove(PtrNode);
    linkedListSetup(PtrNode);
}


/**
 *
 * @Name:  linkedListRemoveNext()
 *
 * @Description: Remove the next node in the list (if not empty) and return it.
 *
 * @param PtrNode - The list from which the node should be removed.
 *
 * @return PTR_LINKED_LIST_NODE- Pointer to the removed node
 *
 *****************************************************************************/
static INLINE PTR_LINKED_LIST_NODE linkedListRemoveNext( LINKED_LIST_NODE *PtrNode )
{
    if( linkedListIsEmpty(PtrNode) )
    {
        return NULL;
    }

    /* Move to the next node and remove it from the list */
    PtrNode = PtrNode->PtrNext;
    linkedListDetach(PtrNode);

    return PtrNode;
}


/**
 *
 * @Name:  linkedListMoveAppend()
 *
 * @Description: Move a node from one list to the other, attaching at the end.
 *
 * @param PtrNode - Node which will be transferred.
 * @param PtrList - The new list to which the node would be move to.
 *
 *****************************************************************************/
static INLINE void linkedListMoveAppend( LINKED_LIST_NODE *PtrNode, LINKED_LIST_NODE *PtrList )
{
    linkedListDetach(PtrNode);
    linkedListAppend(PtrNode, PtrList);
}


/**
 *
 * @Name:  linkedListMovePrepend()
 *
 * @Description: Move a node from one list to the other, attaching at
 *               the beginning.
 *
 * @param PtrNode - Node which will be transferred.
 * @param PtrList - The new list to which the node would be move to.
 *
 *****************************************************************************/
static INLINE void linkedListMovePrepend( LINKED_LIST_NODE *PtrNode, LINKED_LIST_NODE *PtrList )
{
    linkedListDetach(PtrNode);
    linkedListPrepend(PtrNode, PtrList);
}


/**
 *
 * @Name:  linkedListMerge()
 *
 * @Description: Merge two lists. The removed list will be initialized
 *               to NULL list when done.
 *
 * @param PtrRemovedList - List from which all nodes would be removed.
 * @param PtrTargetList  - List to which all nodes would be appended to.
 *
 *****************************************************************************/
static INLINE void linkedListMerge( LINKED_LIST_NODE *PtrRemovedList, LINKED_LIST_NODE *PtrTargetList )
{
    PtrTargetList->PtrPrev->PtrNext  = PtrRemovedList->PtrNext;
    PtrRemovedList->PtrNext->PtrPrev = PtrTargetList->PtrPrev;
    PtrRemovedList->PtrPrev->PtrNext = PtrTargetList;
    PtrTargetList->PtrPrev = PtrRemovedList->PtrPrev;

    // Clean up PtrRemovedList
    linkedListSetup(PtrRemovedList);
}


/**
 *
 * @Name:  linkedListRemoveList()
 *
 * @Description: Remove a set of nodes from one list and move them into
 *               another list. If the head list is empty, or if the end
 *               node if the head, then no action will occur.
 *
 * @author  Gerry Smith (12/21/2013)
 * @param PtrNewList - Pointer to root node for the new list.
 * @param PtrHead    - Pointer to head of list from which entries will be removed.
 * @param PtrNode    - Pointer to last node to be removed from list pointed to by
 *                     head.  This node *must* be present in the head list.
 *
 *****************************************************************************/
static INLINE void linkedListRemoveList( LINKED_LIST_NODE *PtrNewList,
                                         LINKED_LIST_NODE *PtrHead,
                                         LINKED_LIST_NODE *PtrNode )
{
    LINKED_LIST_NODE    *PtrNewFirst = PtrNode->PtrNext;    // Node's next will now become first item in head

    // If source list is empty, or we're only cutting the head, then nothing to do
    if( linkedListIsEmpty(PtrHead)  ||  PtrHead == PtrNode )
    {
        linkedListSetup(PtrNewList);
        return;
    }

    // Move first node of head to head of newList
    PtrNewList->PtrNext = PtrHead->PtrNext;       // New list starts with first item in old list
    PtrNewList->PtrNext->PtrPrev = PtrNewList;    // Make first item point back to newList head

    // Node will now be the tail of the new list
    PtrNewList->PtrPrev = PtrNode;
    PtrNode->PtrNext = PtrNewList;

    // Update head to point to newFirst node
    PtrHead->PtrNext = PtrNewFirst;
    PtrNewFirst->PtrPrev = PtrHead;
}


/**
 *
 * @Name:  linkedListRemoveNum()
 *
 * @Description: Remove a specific number of nodes from the list and
 *               move them into the newList provided. If there aren't
 *               sufficient nodes in the list, nothing is returned.
 *
 * @author  Gerry Smith (12/21/2013)
 * @param PtrNewList - Pointer to root node for the new list.
 * @param PtrList    - Pointer to root of list from which to remove nodes.
 * @param Num        - Number of nodes to remove from the list.
 *
 *****************************************************************************/
static INLINE void linkedListRemoveNum( LINKED_LIST_NODE *PtrNewList,
                                        LINKED_LIST_NODE *PtrList,
                                        U32 Num )
{
    LINKED_LIST_NODE    *PtrNode = PtrList;   // Start search at the head

    /* Walk through the list to find the Nth node */
    while( Num-- )
    {
        PtrNode = PtrNode->PtrNext;
    }

    /* Remove the list from the node we found */
    linkedListRemoveList(PtrNewList, PtrList, PtrNode);
}


/**
 *
 * @Name:  linkedListNextObject()
 *
 * @Description: Given a list pointer, return the address of the first/next
 *               node's containing structure.
 *
 * @param LIST        - The pointer to the list itself.
 * @param STRUCT_TYPE - The data structure type containing the node entry.
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node.
 *
 *****************************************************************************/
#define linkedListNextObject( LIST, STRUCT_TYPE, NODE_NAME )     ((STRUCT_TYPE *)((U32)(LIST)->PtrNext - OFFSETOF(STRUCT_TYPE, NODE_NAME)))


/**
 *
 * @Name:  linkedListLastObject()
 *
 * @Description: Given a list pointer, return the address of the last node's
 *               containing structure
 *
 * @param LIST        - The pointer to the list itself.
 * @param STRUCT_TYPE - The data structure type containing the node entry.
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node.
 *
 *****************************************************************************/
#define linkedListLastObject( LIST, STRUCT_TYPE, NODE_NAME )      ((STRUCT_TYPE *)((U32)(LIST)->PtrPrev - OFFSETOF(STRUCT_TYPE, NODE_NAME)))


#define linkedListTraverseFromObj( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME, HEAD )                             \
    for( RetObj=HEAD,                                                               /* Get list head */             \
         TmpObj=linkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME);   /* Get next node */             \
         &RetObj->NODE_NAME != LIST;                                                /* check for end of list */     \
         RetObj=TmpObj, TmpObj=linkedListNextObject(&TmpObj->NODE_NAME, STRUCT_TYPE, NODE_NAME) )

/**
 *
 * @Name:  linkedListTraverse()
 *
 * @Description: Traverse linked list. The current node can be removed while
 *               this traversal.
 *
 * @param RetObj      - User-provided pointer that will point to each successive
 *                      node being traversed
 * @param TmpObj      - User-provided temporary pointer used to traverse the list
 * @param LIST        - List to be traveresed
 * @param STRUCT_TYPE - Object type
 * @param NODE_NAME   - Name of the member
 *
 *****************************************************************************/
#define linkedListTraverse( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME )                                          \
    for( RetObj=linkedListNextObject(LIST, STRUCT_TYPE, NODE_NAME),                 /* Get list head */             \
         TmpObj=linkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME);   /* Get next node */             \
         &RetObj->NODE_NAME != LIST;                                                /* Check for end of list */     \
         RetObj=TmpObj, TmpObj=linkedListNextObject(&TmpObj->NODE_NAME, STRUCT_TYPE, NODE_NAME) )


#define linkedListTraverseReverseFromObj( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME, TAIL )                      \
    for( RetObj=TAIL,                                                               /* Get list tail */             \
         TmpObj=linkedListLastObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME);   /* Get prev node */             \
         &RetObj->NODE_NAME != LIST;                                                /* Check for end of list */     \
         RetObj=TmpObj, TmpObj=linkedListLastObject(&TmpObj->NODE_NAME, STRUCT_TYPE, NODE_NAME) )


/**
 *
 * @Name:  linkedListTraverseReverse()
 *
 * @Description: Traverse linked list in reverse order. The current node can be
 *               removed while this traversal.
 *
 * @param RetObj      - User-provided pointer that will point to each successive
 *                      node being traversed
 * @param TmpObj      - User-provided temporary pointer used to traverse the list
 * @param LIST        - List to be traveresed
 * @param STRUCT_TYPE - Object type
 * @param NODE_NAME   - Name of the member
 *
 *****************************************************************************/
#define linkedListTraverseReverse( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME )                                   \
    for( RetObj=linkedListLastObject(LIST, STRUCT_TYPE, NODE_NAME),                 /* Get list tail */             \
         TmpObj=linkedListLastObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME);   /* Get prev node */             \
         &RetObj->NODE_NAME != LIST;                                                /* Check for end of list */     \
         RetObj=TmpObj, TmpObj=linkedListLastObject(&TmpObj->NODE_NAME, STRUCT_TYPE, NODE_NAME) )


/*
 *-----------------------------------------------------------------------------
 *-----------------------------------------------------------------------------
 *
 * Define functions for singly-linked lists
 *
 *-----------------------------------------------------------------------------
 *-----------------------------------------------------------------------------
 */

/*
 * Define the tree root
 */
typedef struct _SINGLY_LINKED_LIST_ROOT
{
    struct _SINGLY_LINKED_LIST_NODE *PtrHead;     // Private pointers used only from this header file
    struct _SINGLY_LINKED_LIST_NODE *PtrTail;     // Private pointers used only from this header file
} SINGLY_LINKED_LIST_ROOT, *PTR_SINGLY_LINKED_LIST_ROOT;

/*
 * Define the node entry
 */
typedef struct _SINGLY_LINKED_LIST_NODE
{
    struct _SINGLY_LINKED_LIST_NODE *PtrNext;     // Private pointers used only from this header file
} SINGLY_LINKED_LIST_NODE, *PTR_SINGLY_LINKED_LIST_NODE;


/**
 *
 * @Name:  singlyLinkedListSetup()
 *
 * @Description: Setup a new linked list.
 *
 * @param PtrList - Pointer to the "root" node of the list
 *
 *****************************************************************************/
static INLINE void singlyLinkedListSetup( SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrList->PtrHead = NULL;
    PtrList->PtrTail = NULL;
}


/**
 *
 * @Name:  singlyLinkedListIsEmpty()
 *
 * @Description: Check for empty list.
 *
 * @param PtrList - List which needs to be checked
 *
 * @retval TRUE  - List is empty
 * @retval FALSE - List is not empty
 *
 *****************************************************************************/
static INLINE BOOL singlyLinkedListIsEmpty( SINGLY_LINKED_LIST_ROOT *PtrList )
{
    return (BOOL)(PtrList->PtrHead == NULL);
}


/**
 *
 * @Name:  singlyLinkedListIsPresent()
 *
 * @Description: Check for node within a list
 *
 * @param PtrNode - Node to be searched for within the list
 * @param PtrList - List to be searched
 *
 * @retval TRUE  - Node is present in the list
 * @retval FALSE - Node is not present in the list
 *
 *****************************************************************************/
static INLINE BOOL singlyLinkedListIsPresent( SINGLY_LINKED_LIST_NODE *PtrNode,
                                              SINGLY_LINKED_LIST_ROOT *PtrList )
{
    SINGLY_LINKED_LIST_NODE *PtrTemp;

    for( PtrTemp = PtrList->PtrHead; PtrTemp != NULL; PtrTemp = PtrTemp->PtrNext )
    {
        if( PtrTemp == PtrNode )
        {
            return TRUE;
        }
    }

    return FALSE;
}


/**
 *
 * @Name:  singlyLinkedListAppend()
 *
 * @Description: Add new linked node at the end of a list.
 *
 * @param PtrNode - Node which needs to be added
 * @param PtrList - List to which the node would be appended
 *
 *****************************************************************************/
static INLINE void singlyLinkedListAppend( SINGLY_LINKED_LIST_NODE *PtrNode,
                                           SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrNode->PtrNext = NULL;

    if( PtrList->PtrHead == NULL )
    {
        PtrList->PtrHead = PtrNode;
    }
    else
    {
        PtrList->PtrTail->PtrNext = PtrNode;
    }

    PtrList->PtrTail = PtrNode;
}


/**
 *
 * @Name:  singlyLinkedListAppendList()
 *
 * @Description: Add new linked nodes at the end of a list.
 *
 * @param PtrInsert - Nodes which needs to be added
 * @param PtrList   - List to which the node would be appended
 *
 *****************************************************************************/
static INLINE void singlyLinkedListAppendList( SINGLY_LINKED_LIST_ROOT *PtrInsert,
                                               SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrInsert->PtrTail->PtrNext = NULL;
    if( PtrList->PtrTail )
    {
        PtrList->PtrTail->PtrNext = PtrInsert->PtrHead;
    }

    PtrList->PtrTail = PtrInsert->PtrTail;
    if( PtrList->PtrHead == NULL )
    {
        PtrList->PtrHead = PtrInsert->PtrHead;
    }
}


/**
 *
 * @Name:  singlyLinkedListPrependList()
 *
 * @Description: Add new linked nodes at the head of a list.
 *
 * @param PtrInsert - Nodes which needs to be added
 * @param PtrList   - List to which the node would be appended
 *
 *****************************************************************************/
static INLINE void singlyLinkedListPrependList( SINGLY_LINKED_LIST_ROOT *PtrInsert,
                                                SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrInsert->PtrTail->PtrNext = PtrList->PtrHead;
    PtrList->PtrHead = PtrInsert->PtrHead;

    if( PtrList->PtrTail == NULL )
    {
        PtrList->PtrTail = PtrInsert->PtrTail;
    }
}


/**
 *
 * @Name:  singlyLinkedListRemoveHead()
 *
 * @Description: Remove the head node from the given singly linked list.
 *
 * @author Gerry Smith (9/7/2013)
 * @param PtrList - List from which to remove the head
 *
 * @return PTR_SINGLY_LINKED_LIST_NODE - Pointer to the removed node
 *
 *****************************************************************************/
static INLINE PTR_SINGLY_LINKED_LIST_NODE singlyLinkedListRemoveHead( SINGLY_LINKED_LIST_ROOT *PtrList )
{
    SINGLY_LINKED_LIST_NODE *PtrNode = PtrList->PtrHead;

    if( PtrList->PtrHead != NULL )
    {
        PtrList->PtrHead = PtrNode->PtrNext;

        if( PtrList->PtrHead == NULL )
        {
            PtrList->PtrTail = NULL;
        }
    }
    return PtrNode;
}


/**
 *
 * @Name:  singlyLinkedListPrepend()
 *
 * @Description: Add new linked node at the beginning of a list.
 *
 * @param PtrNode - Node which needs to be added
 * @param PtrList - List to which the node would be attached at the head
 *
 *****************************************************************************/
static INLINE void singlyLinkedListPrepend( SINGLY_LINKED_LIST_NODE *PtrNode,
                                            SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrNode->PtrNext = PtrList->PtrHead;
    PtrList->PtrHead = PtrNode;

    if( PtrList->PtrTail == NULL )
    {
        PtrList->PtrTail = PtrNode;
    }
}


/**
 *
 * @Name:  singlyLinkedListMerge()
 *
 * @Description: Merge two lists. The removed list will be initialized to
 *               NULL list when done.
 *
 * @param PtrRemovedList    List from which all nodes would be removed
 * @param PtrTargetList     List to which all nodes would be appended to
 *
 *****************************************************************************/
static INLINE void singlyLinkedListMerge( SINGLY_LINKED_LIST_ROOT *PtrRemovedList,
                                          SINGLY_LINKED_LIST_ROOT *PtrTargetList )
{
    singlyLinkedListAppendList(PtrRemovedList, PtrTargetList);

    // Clean up PtrRemovedList
    singlyLinkedListSetup(PtrRemovedList);
}


/**
 *
 * @Name:  singlyLinkedListMergePrepend()
 *
 * @Description: Merge two lists with removed list at head. The removed list
 *               will be initialized to NULL list when done.
 *
 * @param PtrRemovedList    List from which all nodes would be removed
 * @param PtrTargetList     List to which all nodes would be prepended to
 *
 *****************************************************************************/
static INLINE void singlyLinkedListMergePrepend( SINGLY_LINKED_LIST_ROOT *PtrRemovedList,
                                                 SINGLY_LINKED_LIST_ROOT *PtrTargetList )
{
    singlyLinkedListPrependList(PtrRemovedList, PtrTargetList);

    // Clean up PtrRemovedList
    singlyLinkedListSetup(PtrRemovedList);
}


/**
 *
 * @Name:  SinglyLinkedListDetach()
 *
 * @Description: Create new list by removing head to specified node of existing list.
 *
 * @param PtrOriginalList - List from which nodes would be removed
 * @param PtrNewList      - List to which contains specified subset of original list
 * @param PtrNode         - Last node to be removed from original list and put into new list.
 *
 *****************************************************************************/
static INLINE void singlyLinkedListDetach( SINGLY_LINKED_LIST_ROOT *PtrOriginalList,
                                           SINGLY_LINKED_LIST_ROOT *PtrNewList,
                                           SINGLY_LINKED_LIST_NODE *PtrNode )
{
    PtrNewList->PtrHead = PtrOriginalList->PtrHead;
    PtrNewList->PtrTail = PtrNode;
    PtrOriginalList->PtrHead = PtrNode->PtrNext;
    PtrNode->PtrNext = NULL;

    if( PtrOriginalList->PtrTail == PtrNode )
    {
        PtrOriginalList->PtrTail = NULL;
    }
}


/**
 *
 * @Name:  singlyLinkedListGetObject()
 *
 * @Description: Given a node pointer, return the address of the containing object.
 *
 * @param NODE        - The pointer to the node itself
 * @param STRUCT_TYPE - The data structure type containing the node entry
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node
 *
 *****************************************************************************/
#define singlyLinkedListGetObject( NODE, STRUCT_TYPE, NODE_NAME )     \
                            ((STRUCT_TYPE *)((U32)(NODE) - OFFSETOF(STRUCT_TYPE, NODE_NAME)))

/**
 *
 * @Name:  singlyLinkedListFirstObject()
 *
 * @Description: Given a node pointer, return the address of the list's
 *               first structure.
 *
 * @param LIST        - The pointer to the list itself
 * @param STRUCT_TYPE - The data structure type containing the node entry
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node
 *
 *****************************************************************************/
#define singlyLinkedListFirstObject( LIST, STRUCT_TYPE, NODE_NAME )   \
                            ((STRUCT_TYPE *)((LIST)->PtrHead==NULL ? NULL : singlyLinkedListGetObject((LIST)->PtrHead, STRUCT_TYPE, NODE_NAME)))

/**
 *
 * @Name:  singlyLinkedListNextObject()
 *
 * @Description: Given a node pointer, return the address of the node's
 *               containing structure.
 *
 * @param NODE        - The pointer to the list itself
 * @param STRUCT_TYPE - The data structure type containing the node entry
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node
 *
 *****************************************************************************/
#define singlyLinkedListNextObject( NODE, STRUCT_TYPE, NODE_NAME )    \
                            ((STRUCT_TYPE *)((NODE)->PtrNext==NULL ? NULL : singlyLinkedListGetObject((NODE)->PtrNext, STRUCT_TYPE, NODE_NAME)))

/**
 *
 * @Name:  singlyLinkedListTraverse()
 *
 * @Description: Traverse singly linked list. The current node can be
 *               removed during this traversal.
 *
 * @param RetObj      - User-provided pointer that will point to each
 *                      successive node being traversed
 * @param TmpObj      - User-provided temporary object pointer used to
 *                      traverse the list
 * @param LIST        - List to be traveresed
 * @param STRUCT_TYPE - Object type
 * @param NODE_NAME   - Name of the member
 *
 *****************************************************************************/
#define singlyLinkedListTraverse( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME )                                                      \
    for( RetObj=singlyLinkedListFirstObject(LIST, STRUCT_TYPE, NODE_NAME),                      /* Get first node */                  \
         TmpObj=(RetObj==NULL ? NULL : singlyLinkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME));    /* Get next obj */  \
         RetObj != NULL;                                                                        /* Check for end of list */            \
         RetObj=TmpObj, TmpObj=(TmpObj==NULL ? NULL : singlyLinkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME)) )



typedef struct _ATOMIC_SINGLY_LINKED_LIST_ROOT
{
    struct _SINGLY_LINKED_LIST_NODE *PtrHead;     // Private pointers used only from this header file
} ATOMIC_SINGLY_LINKED_LIST_ROOT, *PTR_ATOMIC_SINGLY_LINKED_LIST_ROOT;

/*
 * Define the node entry
 */
typedef struct _ATOMIC_SINGLY_LINKED_LIST_NODE
{
    struct _SINGLY_LINKED_LIST_NODE *PtrNext;     // Private pointers used only from this header file
} ATOMIC_SINGLY_LINKED_LIST_NODE, *PTR_ATOMIC_SINGLY_LINKED_LIST_NODE;


/**
 *
 * @Name:  atomicSinglyLinkedListSetup()
 *
 * @Description: Setup a new linked list.
 *
 * @param PtrList - Pointer to the "root" node of the list
 *
 *****************************************************************************/
static INLINE void atomicSinglyLinkedListSetup( ATOMIC_SINGLY_LINKED_LIST_ROOT *PtrList )
{
    PtrList->PtrHead = NULL;
}


/**
 *
 * @Name:  atomicSinglyLinkedListIsEmpty()
 *
 * @Description: Check for empty list.
 *
 * @param PtrList - List which needs to be checked
 *
 * @retval TRUE  - List is empty
 * @retval FALSE - List is not empty
 *
 *****************************************************************************/
static INLINE BOOL atomicSinglyLinkedListIsEmpty( ATOMIC_SINGLY_LINKED_LIST_ROOT *PtrList )
{
    return (BOOL)(PtrList->PtrHead == NULL);
}


/**
 *
 * @Name:  atomicSinglyLinkedListGetObject()
 *
 * @Description: Given a node pointer, return the address of the containing object.
 *
 * @param NODE        - The pointer to the node itself
 * @param STRUCT_TYPE - The data structure type containing the node entry
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node
 *
 *****************************************************************************/
#define atomicSinglyLinkedListGetObject( NODE, STRUCT_TYPE, NODE_NAME )     \
                            ((STRUCT_TYPE *)((U32)(NODE) - OFFSETOF(STRUCT_TYPE, NODE_NAME)))

/**
 *
 * @Name:  unsafeAtomicSinglyLinkedListNextObject()
 *
 * @Description: Given a node pointer, return the address of the node's
 *               containing structure.
 *
 * @param NODE        - The pointer to the list itself
 * @param STRUCT_TYPE - The data structure type containing the node entry
 * @param NODE_NAME   - The field name within STRUCT_TYPE of this node
 *
 *****************************************************************************/
#define unsafeAtomicSinglyLinkedListNextObject( NODE, STRUCT_TYPE, NODE_NAME )    \
                            ((STRUCT_TYPE *)((NODE)->PtrNext==NULL ? NULL : atomicSinglyLinkedListGetObject((NODE)->PtrNext, STRUCT_TYPE, NODE_NAME)))


/**
 *
 * @Name:  unsafeAtomicSinglyLinkedListTraverse()
 *
 * @Description: Traverse singly linked list. The current node can be
 *               removed during this traversal.
 *
 * @param RetObj      - User-provided pointer that will point to each
 *                      successive node being traversed
 * @param TmpObj      - User-provided temporary object pointer used to
 *                      traverse the list
 * @param LIST        - List to be traveresed
 * @param STRUCT_TYPE - Object type
 * @param NODE_NAME   - Name of the member
 *
 *****************************************************************************/
#define unsafeAtomicSinglyLinkedListTraverse( RetObj, TmpObj, LIST, STRUCT_TYPE, NODE_NAME )                                                       \
    for( RetObj=singlyLinkedListFirstObject(LIST, STRUCT_TYPE, NODE_NAME),                      /* Get first node */                                \
         TmpObj=(RetObj==NULL ? NULL : unsafeAtomicSinglyLinkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME));    /* Get next obj */  \
         RetObj != NULL;                                                                        /* Check for end of list */                         \
         RetObj=TmpObj, TmpObj=(TmpObj==NULL ? NULL : unsafeAtomicSinglyLinkedListNextObject(&RetObj->NODE_NAME, STRUCT_TYPE, NODE_NAME)) )

#endif
