//
// Created by a1807 on 2026/5/27.
//
#include "myRTOS.h"
#include "task.h"

TCB_t * volatile pxCurrentTCB = NULL;

extern TCB_t Task1TCB;
extern TCB_t Task2TCB;

/* 任务就绪列表 */
List_t pxReadyTasksLists[ configMAX_PRIORITIES ];

static void prvInitialiseNewTask(TaskFunction_t pxTaskCode,
								 const char* const pcName,
								 const uint32_t ulStackDepth,
								 void* const pvParameters,
								 TaskHandle_t* const pxCreatedTask,
								 TCB_t* pxNewTCB);

#if ( configSUPPORT_STATIC_ALLOCATION == 1 )
/*
 * @brief  静态创建任务函数
 * @param  pxTaskCode 任务入口，返回值为void，输入参数为void的函数指针
 * @param  pcName 任务名称，字符串形式
 * @param  ulStackDepth	任务栈大小，单位为字
 * @param  pvParameters 任务形参
 * @param  puxStackBuffer 任务栈起始地址
 * @param  pxTaskBuffer 任务控制块指针
 * @return	无
 */
TaskHandle_t xTaskCreateStatic( TaskFunction_t pxTaskCode,		/* 任务入口 */
								const char * const pcName,			/* 任务名称*/
								const uint32_t ulStackDepth,		/* 任务栈大小，单位为字 */
								void * const pvParameters,			/* 任务形参 */
								StackType_t * const puxStackBuffer,	/* 任务栈起始地址 */
								TCB_t * const pxTaskBuffer )		/* 任务控制块指针 */
{
	/* 任务控制块和栈的内存需要事先定义好，是静态的内存，任务删除时，内存不能释放 */
	TCB_t * pxNewTCB;
	TaskHandle_t xReturn;

	if ((puxStackBuffer != NULL) && (pxTaskBuffer != NULL))
	{
		pxNewTCB = (TCB_t *)pxTaskBuffer;	/* 将任务控制块指针指向任务控制块内存 */
		pxNewTCB->pxStack = puxStackBuffer;	/* 将任务控制块的栈起始地址指向任务栈内存 */
		prvInitialiseNewTask( pxTaskCode,        /* 任务入口 */
							pcName,            /* 任务名称，字符串形式 */
							ulStackDepth,      /* 任务栈大小，单位为字 */
							pvParameters,      /* 任务形参 */
							&xReturn,          /* 任务句柄 */
							pxNewTCB);         /* 任务栈起始地址 */
	}
	else
	{
		xReturn = NULL;
	}
	return xReturn;
}
#endif


/*
 * @brief  初始化新任务
 * @param  pxTaskCode 任务入口，返回值为void，输入参数为void的函数指针
 * @param  pcName 任务名称，字符串形式
 * @param  ulStackDepth	任务栈大小，单位为字
 * @param  pvParameters 任务形参
 * @param  pxCreatedTask 任务句柄
 * @param  pxNewTCB	任务控制块指针
 * @return	无
 */
static void prvInitialiseNewTask(TaskFunction_t pxTaskCode,
								 const char* const pcName,
								 const uint32_t ulStackDepth,
								 void* const pvParameters,
								 TaskHandle_t* const pxCreatedTask,
								 TCB_t* pxNewTCB)
{
	StackType_t* pxTopOfStack;		/* 栈顶指针 */
	UBaseType_t x;

	pxTopOfStack = pxNewTCB->pxStack + (ulStackDepth - 1);		/* 获取栈顶指针 */
	pxTopOfStack = (StackType_t *)(((uint32_t )pxTopOfStack )&(~((uint32_t)0x0007)));	/* 栈顶向下做8字节对其 */

	/* 将任务名字存储到TCP中 */
	for (x = (UBaseType_t)0; x < (UBaseType_t)configMAX_TASK_NAME_LEN; x++)
	{
		pxNewTCB->pcTaskName[x] = pcName[x];	/* 将任务名称复制到任务控制块中 */
		if (pcName[x] == 0x00)		{
			break;	/* 复制到字符串结束符时，停止复制 */
		}
	}
	pxNewTCB->pcTaskName[configMAX_TASK_NAME_LEN - 1] = 0x00;	/* 确保任务名称以字符串结束符结尾 */
	/* 初始化TCB中的xStateListItem节点 */
	vListInitialiseItem( &( pxNewTCB->xStateListItem ) );
	/* 设置xStateListItem节点的拥有者 */
	listSET_LIST_ITEM_OWNER( &( pxNewTCB->xStateListItem ), pxNewTCB );

	/* 初始化任务栈 */
	pxNewTCB->pxTopOfStack = pxPortInitialiseStack( pxTopOfStack,
								pxTaskCode,
								pvParameters );
	/* 让任务句柄指向任务控制块 */
	if ( ( void * ) pxCreatedTask != NULL )
	{
		*pxCreatedTask = ( TaskHandle_t ) pxNewTCB;
	}

}
/*
 * @brief  初始化任务就绪列表
 * @param  无
 * @return	无
 */
void prvInitialiseTaskLists(void)
{
	UBaseType_t uxPriority;
	for (uxPriority = (UBaseType_t)0U;
		 uxPriority < (UBaseType_t)configMAX_PRIORITIES;
		 uxPriority++)
	{
		vListInitialise(&(pxReadyTasksLists[uxPriority]));
	}
}

/*
 * @brief  启动调度器函数，调用该函数后，系统开始调度任务，进入多任务运行状态
 * @param  无
 * @return	无
 */
void vTaskStartScheduler( void )
{
	pxCurrentTCB = &Task1TCB;	/* 将当前运行的任务控制块指针指向第一个任务控制块 */
	if ( xPortStartScheduler() != pdFALSE )
	{
		/* 调度器启动成功，则不会返回，即不会来到这里 */
	}
}

void vTaskSwitchContext( void )
{
	/* 两个任务轮流切换 */
	if ( pxCurrentTCB == &Task1TCB )
	{
		pxCurrentTCB = &Task2TCB;
	}
	else
	{
		pxCurrentTCB = &Task1TCB;
	}
}
