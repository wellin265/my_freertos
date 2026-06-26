//
// Created by a1807 on 2026/5/27.
//

#ifndef MY_RTOS_TASK_H
#define MY_RTOS_TASK_H

#include "list.h"

#define taskYIELD()                 portYIELD()

/* 任务句柄 */
typedef void * TaskHandle_t;

TaskHandle_t xTaskCreateStatic( TaskFunction_t pxTaskCode,		/* 任务入口，返回值为void，输入参数为void的函数指针 */
								const char * const pcName,			/* 任务名称*/
								const uint32_t ulStackDepth,		/* 任务栈大小，单位为字 */
								void * const pvParameters,			/* 任务形参 */
								StackType_t * const puxStackBuffer,	/* 任务栈起始地址 */
								TCB_t * const pxTaskBuffer );		/* 任务控制块指针 */

void prvInitialiseTaskLists( void );
void vTaskStartScheduler( void );
void vTaskSwitchContext( void );

#endif //MY_RTOS_TASK_H
