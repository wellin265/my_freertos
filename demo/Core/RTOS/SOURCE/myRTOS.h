//
// Created by a1807 on 2026/5/27.
//

#ifndef MY_RTOS_FREERTOS_H
#define MY_RTOS_FREERTOS_H

#include "projdefs.h"
#include "portable.h"
#include "config.h"
#include "list.h"

typedef struct tskTaskControlBlock
{
	volatile StackType_t* pxTopOfStack;	/* 指向任务栈顶的指针 */
	ListItem_t xStateListItem;			/* 任务状态链表节点 */
	StackType_t* pxStack;				/* 栈起始地址 */
	char pcTaskName[configMAX_TASK_NAME_LEN];	/* 任务名称 */
}tskTCB;
typedef tskTCB TCB_t;

#endif //MY_RTOS_FREERTOS_H