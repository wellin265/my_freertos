//
// Created by a1807 on 2026/5/24.
//
#include "myRTOS.h"
#include <stdlib.h>
#include "list.h"

/*
 * @brief   链表节点初始化函数
 * @param   pxItem 待初始化的链表节点指针
 * @return	无
 */
void vListInitialiseItem(ListItem_t* const pxItem)
{
	pxItem->pvContainer = NULL;		/* 将节点的指向该节点所在的链表的指针指向NULL */
}

/*
 * @brief   链表根节点初始化函数
 * @param   pxList 待初始化的链表根节点指针
 * @return	无
 */
void vListInitialise(List_t* const pxList)
{
	pxList->pxIndex = (ListItem_t*)&pxList->xListEnd;	/* 将索引指针指向链表结束节点 */
	pxList->xListEnd.xItemValue = portMAX_DELAY;			/* 将链表结束节点的辅助值设置为最大值，确保它永远位于链表末尾 */
	pxList->xListEnd.pxNext = (ListItem_t*)&pxList->xListEnd;	/* 将链表结束节点的下一节点指针指向自己，形成一个循环链表 */
	pxList->xListEnd.pxPrevious = (ListItem_t*)&pxList->xListEnd;	/* 将链表结束节点的上一节点指针指向自己，形成一个循环链表 */
	pxList->uxNumberOfItems = 0U;					/* 初始化链表中的节点数量为0 */
}

/*
 * @brief   将节点插入到链表的尾部
 * @param   pxList 待插入节点的链表根节点指针
 * @param   pxNewListItem 待插入的链表节点指针
 * @return	无
 */
void vListInsertEnd(List_t* const pxList, ListItem_t* const pxNewListItem)
{
	ListItem_t* const pxIndex = pxList->pxIndex;	/* 获取链表当前索引根节点指针 */

	pxNewListItem->pxNext = pxIndex;					/* 将新节点的下一节点指针指向当前索引节点 */
	pxNewListItem->pxPrevious = pxIndex->pxPrevious;	/* 将新节点的上一节点指针指向当前索引节点的上一节点 */
	pxIndex->pxPrevious->pxNext = pxNewListItem;		/* 将当前索引节点的上一节点的下一节点指针指向新节点 */
	pxIndex->pxPrevious = pxNewListItem;					/* 将当前索引节点的上一节点指针指向新节点 */
	pxNewListItem->pvContainer = (void *)pxList;			/* 将新节点的容器指针指向链表根节点 */
	pxList->uxNumberOfItems++;						/* 链表中的节点数量加1 */
}

/*
 * @brief   将节点按顺序插入到链表
 * @param   pxList 待插入节点的链表根节点指针
 * @param   pxNewListItem 待插入的链表节点指针
 * @return	无
 */
void vListInsert(List_t* const pxList, ListItem_t* const pxNewListItem)
{
	ListItem_t* pxIterator;	/* 定义一个迭代器指针 */
	const TickType_t xValueOfInsertion = pxNewListItem->xItemValue;	/* 获取新节点的辅助值 */

	if (xValueOfInsertion == portMAX_DELAY)		/* 如果为最大值，直接插入哨兵节点前 */
	{
		pxIterator = pxList->xListEnd.pxPrevious;	/* 将哨兵节点的上一节点指针指向新节点 */
	}
	else
	{
		/* 从链表的头部开始遍历，找到第一个辅助值大于新节点的前一个节点 */
		for (pxIterator = (ListItem_t *)&(pxList->xListEnd); pxIterator->pxNext->xItemValue <= xValueOfInsertion; pxIterator = pxIterator->pxNext) {}
	}

	pxNewListItem->pxNext = pxIterator->pxNext;	/* 将新节点的下一节点指针指向迭代器当前节点的下一节点 */
	pxNewListItem->pxNext->pxPrevious = pxNewListItem;	/* 将新节点的下一个节点的指向前一个节点的指针指向新节点 */
	pxNewListItem->pxPrevious = pxIterator;		/* 将新节点的上一节点指针指向迭代器当前节点 */
	pxIterator->pxNext = pxNewListItem;			/* 将迭代器当前节点的下一个节点指针指向新节点 */

	pxNewListItem->pvContainer = pxList;			/* 记住该节点所在的链表 */
	(pxList->uxNumberOfItems)++;					/* 链表中的节点数量加1 */
}

/*
 * @brief   将节点从链表中删除
 * @param   pxItemToRemove 待删除的节点的指针
 * @return	无
 */
UBaseType_t uxListRemove(ListItem_t* const pxItemToRemove)
{
	List_t* const pxList = (List_t*)pxItemToRemove->pvContainer;	/* 获取待删除节点所在的链表 */
	pxItemToRemove->pxNext->pxPrevious = pxItemToRemove->pxPrevious;
	pxItemToRemove->pxPrevious->pxNext = pxItemToRemove->pxNext;
	/*调整链表的节点索引指针 */
	if ( pxList->pxIndex == pxItemToRemove )
	{
		pxList->pxIndex = pxItemToRemove->pxPrevious;
	}
	/* 初始化该节点所在的链表为空，表示节点还没有插入任何链表 */
	pxItemToRemove->pvContainer = NULL;
	pxItemToRemove->pxNext = NULL;
	pxItemToRemove->pxPrevious = NULL;
	/* 链表节点计数器-- */
	( pxList->uxNumberOfItems )--;
	/* 返回链表中剩余节点的个数 */
	return pxList->uxNumberOfItems;
}