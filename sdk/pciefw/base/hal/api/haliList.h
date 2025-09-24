/***************************************************************************
 *                                                                         *
 *  (c) 2010-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliList.h
 *          Title:  Generic Callback Handler Hal header file
 *     Programmer:  Jeff Mattson
 *  Creation Date:  May 17, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who       Description
 *  ----------  -------   ------------------------------------------------------
 *  05/24/19    PU        PEXSW-1203: Add doxygen module description.
 *  08/29/16    BP        SCGCQ01170352: Updated doxygen comments.
 *  08/13/14    SVN       SCGCQ00738755: Copyright header updated.
 *  07/19/13    AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  03/28/13    JM        Added comment to HALI_LIST_CALLBACK_HEAD to state that
 *                        the code requires PtrNext field to be at offset 0.
 *  07/19/12    DC        In order to support conditional invocation of callbacks,
 *                        modified Invoke Mechanism, Invoke Condition and List
 *                        node structures. Added API for callback
 *                        unregistration. (SCGCQ00301990)
 *  05/17/10    JIM       Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains HAL API and structure definitions for generic Event callbacks.
 *
 *------------------------------------------------------------------------------
 */
#ifndef _HALI_LIST_H
#define _HALI_LIST_H


/** @addtogroup haliList  LIST API
 *
 * LIST API provides support for a generic Event Callback framework.
 *
 *  @{ */

/** Prototype for callback function which is defined outside of the HAL by registration caller */
typedef void (*PTR_HALI_LIST_CALLBACK_FUNC)(void * PtrCallbackData);

/** List Head Flags */
typedef struct _HALI_LIST_HEAD_DESCRIPTOR
{
    /**Union for dword or struct access.*/
    union
    {
        /**Struct for bitwise access. */
        struct
        {
            U32     Initialized         :1;       /**< Initialized flag. */
            U32     Reserved            :31;      /**< Reserved. */
        } Bits;
        /** Dword access*/
        U32 Dword;
    } u;
}HALI_LIST_HEAD_DESCRIPTOR, *PTR_HALI_LIST_HEAD_DESCRIPTOR;



/** Priority for invoking callback. The higher the priority the
 *  sooner it will be invoked.
 */
typedef enum _HALI_LIST_PRIORITY
{
    HALI_LIST_PRIORITY_HIGH,        /**< High Priority */
    HALI_LIST_PRIORITY_LOW,         /**< Low  Priority */
}HALI_LIST_PRIORITY;


/** Invoke Mechanism Match flags is a 2 bit field, which controls the way ControlBits in
  * InvokeMechanism of a list node are the matched with ConditionBits in InvokeCondition
  * at the time of callback invocation. The possible values for the flags are listed using
  * following enum.
  */
typedef enum _HALI_LIST_MATCH_FLAGS
{
    /**
      * Callback will be invoked if at least one of the bits set in
      * ControlBits matches with any of the bits set in ConditionBits
      * or it will be invoked unconditionally if ControlBits is zero.
      */
    HALI_LIST_MATCH_ANY       = 0x0,

    /**
      * Callback will be invoked if all the bits in ControlBits exactly
      * match with all the bits in ConditionBits. Thus, this can be
      * used to match the values exactly.
      */
    HALI_LIST_MATCH_EXACTLY   = 0x1,

    /**
       * Callback will be invoked if all the bits set in ControlBits are
       * also set in ConditionBits.
       */
    HALI_LIST_MATCH_ALL       = 0x2,

    /** Reserved value for future use */
    HALI_LIST_MATCH_RESERVED  = 0x3

} HALI_LIST_MATCH_FLAGS;

#define HALI_LIST_INVOKE_MECHANISM_IGNORE (0x0ul)

/** Invoke mechanism is specified at the time of callback registration.
  * It is comprised of some flags which tell under what condition to invoke the callback.
  * For callbacks which need to be invoked unconditionally set Dword to 0.
  */
typedef union _HALI_LIST_INVOKE_MECHANISM
{
    /**Struct for bitwise access.*/
    struct _HALI_LIST_INVOKE_BITFIELD
    {
        /**
          * ControlBits can contain a bit map or any value from 0 to 0x3FFFFFFF.
          * These bits contain the condition specified at the
          * time of callback registration and which needs to be matched at
          * the time of callback invocation in order to invoke the callback.
          */
        U32 ControlBits         :30;

        /**
          * These flags control the manner in which ControlBits specified at the
          * time of callback registration, need to be matched with the conditions
          * at the time of callback invocation. The list of supported values is defined
          * using enum HALI_LIST_MATCH_FLAGS.
          */
        U32 ControlMatchFlags   :2;
    } Bits;

    U32 Dword;                   /**< Dword access. */
} HALI_LIST_INVOKE_MECHANISM;


/** Invoke condition is comprised of a bit field in which one or more of the bits could be set to
  * indicate if either condition is present or Dword could contain a value up to 0x3FFFFFFF,
  * to have the processing of the callback functionality executed. These bitfields or value denote
  * the condition/s at the time of callback invocation.
  */
typedef union _HALI_LIST_INVOKE_CONDITION
{
    /**Struct for bitwise access.*/
    struct _HALI_LIST_INVOKE_CONDITION_BITFIELD
    {
        U32 ConditionBits :30;     /**< condition bits*/
        U32 Reserved      :2;        /**< Reserved. */
    } Bits;

    U32 Dword;                   /**< Dword access. */
} HALI_LIST_INVOKE_CONDITION;


/* Structure that is passed into callback registration function */
typedef struct _HALI_LIST_CALLBACK_NODE  HALI_LIST_CALLBACK_NODE, *PTR_HALI_LIST_CALLBACK_NODE;

/** Structure that is passed into callback registration function */
struct _HALI_LIST_CALLBACK_NODE
{
     /** Points to next element in link list */
    PTR_HALI_LIST_CALLBACK_NODE  PtrNext;
    /** Pointer to Callback function */
    PTR_HALI_LIST_CALLBACK_FUNC PtrCallback;
    /** Condition to invoke callback */
    HALI_LIST_INVOKE_MECHANISM  InvokeMechanism;
    /** Reserved bits */
    U32                         Reserved;
};

/** List Head structure passed into callback registration
 *  function. Descriptor field has to be initialized to zero by
 *  caller before first registration call.
 *  NOTE: Code requires PtrNext to be at Offset 0 of this
 *  structure.
 */
typedef struct _HALI_LIST_CALLBACK_HEAD
{
    PTR_HALI_LIST_CALLBACK_NODE  PtrNext;       /**< Points to next element in link list.*/
    HALI_OS_HANDLE              OsHndlMutex;    /**< Identifies mutex for this link list. */
    HALI_LIST_HEAD_DESCRIPTOR   Descriptor;     /**< Describes characteristics about link list.*/
} HALI_LIST_CALLBACK_HEAD, * PTR_HALI_LIST_CALLBACK_HEAD;


#define HALI_LIST_CALLBACK_MUTEX_NAME          ("ListCallback Mutex")

/* PROTOTYPES */


 /**
 * @Name:   haliListRegisterCallback()
 *
 * @Description: This API registers a callback which will be
 *               called when a specific event occurs for the
 *               associated firmware component. The Callback
 *               function will be placed at the head or tail of
 *               linked list pointed at by
 *               PtrCallbackLinkListHead depending on what
 *               Priority has been set.
 *
 *               Callback function registered is invoked with follow param:
 *                  PtrCallbackData - Pointer to callback
 *                                      specific data.
 *
 * @param   PtrCallbackLinkListHead - Pointer to global which
 *                                  holds the head of a link
 *                                  list. Link list is comprised
 *                                  of structures which contain
 *                                  registered callback function
 *                                  and mutex for list.
 *
 * @param   PtrRegistrationData     - Pointer to struct containing
 *                                  callback to be registered.The registration
 *                                  data structure must be allocated
 *                                  by caller. It can't be part of the stack.
 *                                  Only the callback pointer should be set by
 *                                  the user in this structure as other fields
 *                                  will get overwritten by the registration
 *                                  API.
 *
 * @param   Priority                 - High or low. High priority
 *                                  callbacks get invoked before
 *                                  low priority callbacks. The
 *                                  later you register the high
 *                                  priority callbacks the
 *                                  higher in priority they
 *                                  become. The later you
 *                                  register low priority
 *                                  callbacks the lower priority
 *                                  they become.
 *
 * @param   InvokeMechanism         - Contains flags which indicate
 *                                  under what condition(s) to
 *                                  invoke the callback. Setting
 *                                  this to 0 causes the callback
 *                                  to be invoked unconditionally.
 *
 * @return  #TRUE if registration is successfull, otherwise
 *          #FALSE.
 *
 * @note  Descriptor field in CallbackLinkListHead structure has
 *        to be initialized to zero prior to the first
 *        registration of a link list using this function.
 *        The design of generic callback mechanism is such that
 *        multiple callbacks can be registered for a particular
 *        event.
 *
 * @note  If this API is called for the same callback function pointer more than once
 *        then this API would fail in the following situations:
 *        -# Node contents are duplicate i.e. both callback func pointer and
 *           InvokeMechanisms match with the node already in list.
 *        -# Matching node in the list has unconditional InvokeMechanism i.e. 0 but node being
 *           added has conditional InvokeMechanism.
 *        -# Matching node in list has conditional InvokeMechanism but node being added has
 *           unconditional InvokeMechanism.
 *        -# InvokeMechanism for the matching node in list and the node to be added have
 *           #HALI_LIST_MATCH_ANY in ControlMatchFlags but different set of ControlBits.
 *
 *****************************************************************************/
BOOL  haliListRegisterCallback(PTR_HALI_LIST_CALLBACK_HEAD PtrCallbackLinkListHead,
                               PTR_HALI_LIST_CALLBACK_NODE  PtrRegistrationData,
                               HALI_LIST_PRIORITY          Priority,
                               HALI_LIST_INVOKE_MECHANISM  InvokeMechanism);

/**
 * @Name:   haliListInvokeCallback()
 *
 * @Description: This API function executes all the callbacks
 *             that were registered for the event which is
 *             associated with CallbackLinkListHead. In future
 *             releases InvokeCondition variable may dictate
 *             that only certain callbacks for the event will be
 *             called.
 *
 * @param   PtrCallbackLinkListHead - Pointer to global which
 *                                  holds the head of a link
 *                                  list. Link list is comprised
 *                                  of structures which contain
 *                                  registered callback function
 *                                  and mutex for list.
 *
 * @param   PtrEventData           - This points to a data
 *                                     specific to the event
 *                                     handler and format is
 *                                     known by the callback
 *                                     routine. It is populated
 *                                     by the HAL event handler.
 *
 * @param   InvokeCondition         - This parameter tells the generic callback handler to only
 *                                  execute the callbacks registered on link list head whose invoke
 *                                  mechanism matches this invoke condition(s). This parameter is ignored
 *                                  for the callbacks that were registered with InvokeMechanism as 0.
 *
 * @return  #TRUE if successfull, otherwise #FALSE.
 *
 *****************************************************************************/
BOOL  haliListInvokeCallback(PTR_HALI_LIST_CALLBACK_HEAD PtrCallbackLinkListHead,
                             void                       *PtrEventData,
                             HALI_LIST_INVOKE_CONDITION  InvokeCondition);


/**
 * @Name:   haliListUnregisterCallback()
 *
 * @Description: This function deregisters a callback so that it will not be called when an
 *               event occurs for the associated firmware component. The Callback function
 *               pointer will be used to locate the first matching callback node to be removed
 *               from the list specified by PtrCallbackLinkListHead. The pointer to the callback node
 *               that was removed from the list will be returned to the user. It is the user's
 *               responsibility to deallocate the memory allocated for it at the time of callback
 *               registration.
 *               If the same callback function was registered multiple times using different
 *               InvokeMechanisms, then this API needs to be called the same number of times
 *               as the registration API to completely remove the callback from the list.
 *
 * @param   PtrCallbackLinkListHead - Pointer to global structure which is the head
 *                                  of a link list from which the callback is to be deregistered.
 *
 * @param   PtrRegistrationData     - Pointer to struct containing callback being deregistered.
 *                                  The callback function pointer will be used to find the first matching
 *                                  node to be removed from  the linked list pointed at by
 *                                  PtrCallbackLinkListHead.
 *
 * @param   MatchInvokeMechanism -  If this flag is #TRUE, then only the specific list node
 *                                 which matches the callback function pointer and the InvokeMechanism
 *                                 specified in PtrRegistrationData will be  unregistered. If this flag is
 *                                 #FALSE, then the first node in the list that matches callback function in
 *                                 PtrRegistrationData will be unregistered and the InvokeMechanism
 *                                 field will be ignored.
 *
 * @return  PTR_HALI_LIST_CALLBACK_NODE  Pointer to the callback node/data-structure that was successfully unregistered.
 *          This API will return NULL, if a match for the callback could not be found in the list or
 *          its memory cannot be freed yet (this may typically happen when MatchInvokeMechanism =
 *          #TRUE and the callback is to be deregistered only for few selective bits and kept registered
 *          for other bits for #HALI_LIST_INVOKE_MECHANISM case).
 *
 * @note  The callback node pointer is returned so that user can free the memory allocated for
 *        it at the time of callback registration.
 *
 *****************************************************************************/
PTR_HALI_LIST_CALLBACK_NODE  haliListUnregisterCallback(PTR_HALI_LIST_CALLBACK_HEAD PtrCallbackLinkListHead,
                               PTR_HALI_LIST_CALLBACK_NODE  PtrRegistrationData,
                               BOOL MatchInvokeMechanism );

/**  @} */

#endif

