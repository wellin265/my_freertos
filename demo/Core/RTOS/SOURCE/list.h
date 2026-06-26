//
// Created by a1807 on 2026/5/24.
//

#ifndef MY_RTOS_LIST_H
#define MY_RTOS_LIST_H

#include "myRTOS.h"

/* 链表节点 */
struct xLIST_ITEM
{
	TickType_t xItemValue;			/* 辅助值，用于帮助节点做顺序排列 */
	struct xLIST_ITEM* pxNext;		/* 指向下一节点 */
	struct xLIST_ITEM* pxPrevious;	/* 指向上一节点 */
	void *pvOwner;					/* 指向拥有该节点的内核对象，通常为TCB */
	void *pvContainer;				/* 指向该节点所在的链表 */
};
typedef struct xLIST_ITEM ListItem_t;	/* 链表节点类型重定义 */

/* 链表精简节点 */
struct xMINI_LIST_ITEM
{
	TickType_t xItemValue;			/* 辅助值，用于帮助节点做顺序排列 */
	struct xLIST_ITEM* pxNext;		/* 指向下一节点 */
	struct xLIST_ITEM* pxPrevious;	/* 指向上一节点 */
};

typedef struct xMINI_LIST_ITEM MiniListItem_t;	/* 精简节点数据类型重定义 */

/* 链表根节点 */
struct xLIST_t
{
	UBaseType_t uxNumberOfItems;		/* 链表中节点的数量 */
	ListItem_t* pxIndex;				/* 指向链表中当前根节点的指针 */
	ListItem_t xListEnd;				/* 哨兵节点，链表的结束节点，永远位于链表的末尾 */
};
typedef struct xLIST_t List_t;			/* 链表根节点类型重定义 */

/*
************************************************************************
*                                宏定义
************************************************************************
*/
/* 初始化节点的拥有者 */
#define listSET_LIST_ITEM_OWNER( pxListItem, pxOwner )\
( ( pxListItem )->pvOwner = ( void * ) ( pxOwner ) )

/* 获取节点拥有者 */
#define listGET_LIST_ITEM_OWNER( pxListItem )\
( ( pxListItem )->pvOwner )

/* 初始化节点排序辅助值 */
#define listSET_LIST_ITEM_VALUE( pxListItem, xValue )\
( ( pxListItem )->xItemValue = ( xValue ) )

/* 获取节点排序辅助值 */
#define listGET_LIST_ITEM_VALUE( pxListItem )\
( ( pxListItem )->xItemValue )

/* 获取链表根节点的节点计数器的值 */
#define listGET_ITEM_VALUE_OF_HEAD_ENTRY( pxList )\
( ( ( pxList )->xListEnd ).pxNext->xItemValue )

/* 获取链表的入口节点 */
#define listGET_HEAD_ENTRY( pxList )\
( ( ( pxList )->xListEnd ).pxNext )

/* 获取节点的下一个节点 */
#define listGET_NEXT( pxListItem )\
( ( pxListItem )->pxNext )

/* 获取链表的最后一个节点 */
#define listGET_END_MARKER( pxList )\
( ( ListItem_t const * ) ( &( ( pxList )->xListEnd ) ) )

/* 判断链表是否为空 */
#define listLIST_IS_EMPTY( pxList )\
( ( BaseType_t ) ( ( pxList )->uxNumberOfItems == ( UBaseType_t ))

/* 获取链表的节点数 */
#define listCURRENT_LIST_LENGTH( pxList )\
( ( pxList )->uxNumberOfItems )

/* 获取链表第一个节点的OWNER，即TCB */
#define listGET_OWNER_OF_NEXT_ENTRY( pxTCB, pxList )	\
{														\
	List_t * const pxConstList = ( pxList );			\
	/* 节点索引指向链表第一个节点 */						\
	( pxConstList )->pxIndex = ( pxConstList )->pxIndex->pxNext;		\
	/* 这个操作有啥用？ */												\
	if( ( void * ) ( pxConstList )->pxIndex == ( void * ) &( ( pxConstList )->xListEnd ) )		\
	{																							\
		( pxConstList )->pxIndex = ( pxConstList )->pxIndex->pxNext;							\
	}																							\
	/* 获取节点的OWNER，即TCB */																	\
	( pxTCB ) = ( pxConstList )->pxIndex->pvOwner;												\
}																								\

void vListInitialiseItem(ListItem_t* const pxItem);		/* 链表节点初始化 */
void vListInitialise(List_t* const pxList);				/* 链表根节点初始化 */
void vListInsertEnd(List_t* const pxList, ListItem_t* const pxNewListItem);	/* 将节点插入到链表的尾部 */
void vListInsert(List_t* const pxList, ListItem_t* const pxNewListItem);	/* 将节点按顺序插入到链表 */
UBaseType_t uxListRemove(ListItem_t* const pxItemToRemove);	/* 将节点从链表中删除 */

#endif //MY_RTOS_LIST_H
