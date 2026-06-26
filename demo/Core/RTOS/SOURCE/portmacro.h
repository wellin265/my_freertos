//
// Created by a1807 on 2026/5/27.
//

#ifndef MY_RTOS_PORTMACRO_H
#define MY_RTOS_PORTMACRO_H

/* 包含标准库头文件 */
#include <sys/cdefs.h>

#include"stdint.h"
#include"stddef.h"
#include "config.h"

/* 数据类型重定义 */
#define portCHAR		char
#define portFLOAT		float
#define portDOUBLE		double
#define portLONG		long
#define portSHORT		short
#define portSTACK_TYPE	uint32_t
#define portBASE_TYPE	long

typedef portSTACK_TYPE StackType_t;
typedef long BaseType_t;
typedef unsigned long UBaseType_t;

#if( configUSE_16_BIT_TICKS == 1 )
typedef uint16_t TickType_t;
#define portMAX_DELAY ( TickType_t ) 0xffff
#else
typedef uint32_t TickType_t;
#define portMAX_DELAY ( TickType_t ) 0xffffffffUL
#endif

/* 中断控制状态寄存器：0xe000ed04
 * Bit 28 PENDSVSET: PendSV 悬起位
 */
#define portNVIC_INT_CTRL_REG               (*(( volatile uint32_t *) 0xe000ed04))
#define portNVIC_PENDSVSET_BIT              ( 1UL << 28UL )

#define portSY_FULL_READ_WRITE              ( 15 )

#define portYIELD()                                 \
do {                                            \
		/* 触发PendSV，产生上下文切换 */              \
		portNVIC_INT_CTRL_REG = portNVIC_PENDSVSET_BIT; \
		__asm volatile ( "dsb" ::: "memory" );      \
		__asm volatile ( "isb" ::: "memory" );      \
} while(0)

/* 不带返回值的关中断函数，不能嵌套，不能在中断里面使用 */
#define portDISABLE_INTERRUPTS() vPortRaiseBASEPRI()
void vPortRaiseBASEPRI( void )
{
	uint32_t ulNewBASEPRI = configMAX_SYSCALL_INTERRUPT_PRIORITY;
	__asm volatile (
	"msr basepri, %0 \n"
	"dsb \n"
	"isb \n"
	:                      /* 无输出操作数 */
	: "r" (ulNewBASEPRI)   /* 输入：ulNewBASEPlokRI 放入一个通用寄存器 */
	: "memory"             /* 告知编译器内存可能被修改，防止重排序 */
	);
}

/* 带返回值的关中断函数，可以嵌套，可以在中断里面使用 */
/* 返回原来basepri寄存器的值，也就是之前屏蔽中断等级 */
#define portSET_INTERRUPT_MASK_FROM_ISR() ulPortRaiseBASEPRI()
static inline uint32_t ulPortRaiseBASEPRI( void )
{
	uint32_t ulReturn;
	uint32_t ulNewBASEPRI = configMAX_SYSCALL_INTERRUPT_PRIORITY;

	__asm__ volatile (
		"mrs %0, basepri      \n"
		"msr basepri, %1      \n"
		"dsb                  \n"	/* 确保 dsb 之前的所有内存访问（读/写）完全完成之后，才执行后面的指令。防止编译器和 CPU 将临界区内的内存访问提前到中断屏蔽生效之前，保证数据一致性。 */
		"isb                  \n"  /* 冲刷 CPU 流水线，强制重新取指。确保 msr basepri 对中断屏蔽的修改立即生效，后续指令不会在旧的中断状态下被错误预取或执行。 */
		: "=r" (ulReturn)           /* 输出：将 basepri 读入 ulReturn */
		: "r" (ulNewBASEPRI)        /* 输入：ulNewBASEPRI 的值写入 basepri */
		: "memory"                  /* 通知编译器内存可能被修改，防止重排 */
	);

	return ulReturn;
}

/* 不带中断保护的开中断函数 */
#define portENABLE_INTERRUPTS() vPortSetBASEPRI(0)
/* 带中断保护的开中断函数 */
#define portCLEAR_INTERRUPT_MASK_FROM_ISR(x) vPortSetBASEPRI(x)
/* 设置 BASEPRI 寄存器的函数 */
void vPortSetBASEPRI( uint32_t ulBASEPRI )
{
	__asm__ volatile (
		"msr basepri, %0 \n"
		:
		: "r" (ulBASEPRI)      /* 输入：ulBASEPRI 放入寄存器 */
		: "memory"             /* 告知编译器内存可能被修改，防止重排序 */
	);
}


#endif //MY_RTOS_PORTMACRO_H
