//
// Created by a1807 on 2026/5/30.
//
#include "myRTOS.h"
#include "task.h"
#include "stm32f1xx_hal.h"

/*
*************************************************************************
*                              宏定义
*************************************************************************
*/
#define portINITIAL_XPSR			        ( 0x01000000 )
#define portSTART_ADDRESS_MASK				( ( StackType_t ) 0xfffffffeUL )
/*
 * 参考资料《STM32F10xxx Cortex-M3 programming manual》4.4.3，百度搜索“PM0056”即可找到这个文档
 * 在Cortex-M中，内核外设SCB中SHPR3寄存器用于设置SysTick和PendSV的异常优先级
 * System handler priority register 3 (SCB_SHPR3) SCB_SHPR3：0xE000 ED20
 * Bits 31:24 PRI_15[7:0]: Priority of system handler 15, SysTick exception
 * Bits 23:16 PRI_14[7:0]: Priority of system handler 14, PendSV
 */
#define portNVIC_SYSPRI2_REG				( * ( ( volatile uint32_t * ) 0xe000ed20 ) )

#define portNVIC_PENDSV_PRI					( ( ( uint32_t ) configKERNEL_INTERRUPT_PRIORITY ) << 16UL )
#define portNVIC_SYSTICK_PRI				( ( ( uint32_t ) configKERNEL_INTERRUPT_PRIORITY ) << 24UL )



/*
*************************************************************************
*                              函数声明
*************************************************************************
*/
void prvStartFirstTask( void ) __attribute__((naked));
void vPortSVCHandler( void ) __attribute__((naked));
void xPortPendSVHandler( void ) __attribute__((naked));


/*
*************************************************************************
*                              任务栈初始化函数
*************************************************************************
*/

static void prvTaskExitError( void )
{
    /* 函数停止在这里 */
    for(;;);
}

/*
 * @brief  初始化任务栈函数
 * @param   pxTopOfStack 任务栈顶指针，指向任务栈的最高地址
 * @param   pxCode 任务入口函数指针
 * @param   pvParameters 任务形参指针
 * @return	返回新的任务栈顶指针，指向任务栈的最低地址
 * @note    在Cortex-M3中，异常发生时，CPU会自动将R0-R3、R12、LR、PC和xPSR这8个寄存器的内容压入当前任务的栈中
 *			因此在初始化任务栈时，需要按照这个顺序将这些寄存器的初始值放入任务栈中，以便在任务切换时能够正确恢复这些寄存器的值，确保任务能够正常运行
 */
StackType_t *pxPortInitialiseStack( StackType_t *pxTopOfStack, TaskFunction_t pxCode, void *pvParameters )
{
    /* 异常发生时，自动加载到CPU寄存器的内容 */
	pxTopOfStack--;
	*pxTopOfStack = portINITIAL_XPSR;	                                    /* xPSR的bit24必须置1 */
	pxTopOfStack--;
	*pxTopOfStack = ( ( StackType_t ) pxCode ) & portSTART_ADDRESS_MASK;	/* PC，即任务入口函数 */
	pxTopOfStack--;
	*pxTopOfStack = ( StackType_t ) prvTaskExitError;	                    /* LR，函数返回地址 */
	pxTopOfStack -= 5;	/* R12, R3, R2 and R1 默认初始化为0 */
	*pxTopOfStack = ( StackType_t ) pvParameters;	                        /* R0，任务形参 */

    /* 异常发生时，手动加载到CPU寄存器的内容 */
	pxTopOfStack -= 8;	/* R11, R10, R9, R8, R7, R6, R5 and R4默认初始化为0 */

	/* 返回栈顶指针，此时pxTopOfStack指向空闲栈 */
    return pxTopOfStack;
}

/*
*************************************************************************
*                              调度器启动函数
*************************************************************************
*/

/*
 * @brief  启动调度器函数，调用该函数后，系统开始调度任务，进入多任务运行状态
 * @param   无
 * @return	无
 * @note    在Cortex-M3中，调度器启动时需要配置PendSV和SysTick这两个异常的优先级为最低，以确保它们不会干扰
 */
BaseType_t xPortStartScheduler( void )
{
    /* 配置PendSV 和 SysTick 的中断优先级为最低 */
	portNVIC_SYSPRI2_REG |= portNVIC_PENDSV_PRI;
	portNVIC_SYSPRI2_REG |= portNVIC_SYSTICK_PRI;

	/* 启动第一个任务，不再返回 */
	prvStartFirstTask();

	/* 不应该运行到这里 */
	return 0;
}

/*
 * @brief  启动第一个任务函数，调用该函数后，第一个任务开始运行
 * @param   无
 * @return	无
 * @note    在Cortex-M3中，启动第一个任务时需要从SCB的VTOR寄存器获取向量表地址，从而获取MSP的初始值，并将MSP设置为这个初始值
 *			然后使能全局中断，最后触发SVC异常来启动第一个任务
 *			使用__attribute__((naked))告诉编译器：不要为这个函数生成任何 prologue（序言）和 epilogue（尾声）代码
 */
__attribute__((naked)) void prvStartFirstTask(void)
{
	__asm volatile(
	   ".syntax unified\n"
	   ".thumb\n"
	   ".align 2\n"  /* 指令对齐 */
	   "ldr r0, =0xE000ED08\n"
	   "ldr r0, [r0]\n"
	   "ldr r0, [r0]\n"
	   "msr msp, r0\n"
	   "cpsie i\n"
	   "cpsie f\n"
	   "dsb\n"
	   "isb\n"
	   "svc 0\n"
	   "nop\n"
	   "nop\n"
	   :
	   :
	   : "r0", "memory"
	);
}

/* 声明外部变量：指向当前任务控制块的指针 */
extern TCB_t * volatile *pxCurrentTCB;

__attribute__((naked)) void vPortSVCHandler( void )
{
	__asm volatile (
		".syntax unified\n"              /* 统一汇编语法 */
		".thumb\n"                       /* Thumb指令集 */
		".align 2\n"  /* 指令对齐 */
		/* 获取当前任务的栈顶指针 */
		"ldr r3, =pxCurrentTCB\n"        /* r3 = pxCurrentTCB变量的地址 */
		"ldr r1, [r3]\n"                 /* r1 = pxCurrentTCB的值（指向TCB） */
		"ldr r0, [r1]\n"                 /* r0 = TCB的第一个成员（pxTopOfStack） */

		/* 从任务栈恢复寄存器 r4-r11 */
		"ldmia r0!, {r4-r11}\n"          /* 加载r4-r11，同时更新r0指针 */

		/* 设置进程栈指针为剩余的栈指针 */
		"msr psp, r0\n"                  /* PSP = 更新后的r0 */
		"isb\n"                          /* 指令同步屏障 */

		/* 设置BASEPRI为0，允许所有中断 */
		"mov r0, #0\n"                   /* r0 = 0 */
		"msr basepri, r0\n"              /* BASEPRI = 0，开中断 */

		/* 修改异常返回行为 */
		"orr r14, #0xd\n"                /* 设置为线程模式+PSP返回 */

		/* 从异常返回，开始执行任务 */
		"bx r14\n"                       /* 跳转到任务执行 */

		: /* 无输出 */
		: /* 无输入 */
		: "r0", "r1", "r3", "memory"     /* 告知编译器这些被修改 */
	);
}

__attribute__((naked)) void xPortPendSVHandler( void )
{
	__asm volatile (
		".syntax unified\n"
		".thumb\n"
		".align 2\n"  /* 指令对齐 */
		/* 保存当前任务现场 */
		"mrs r0, psp\n"
		"isb\n"
		"ldr r3, =pxCurrentTCB\n"
		"ldr r2, [r3]\n"
		"stmdb r0!, {r4-r11}\n"
		"str r0, [r2]\n"

		/* 准备切换，保存寄存器 */
		"stmdb sp!, {r3, r14}\n"

		/* 进入临界区 */
		"mov r0, %0\n"
		"msr basepri, r0\n"
		"dsb\n"
		"isb\n"

		/* 选择下一个任务 */
		"bl vTaskSwitchContext\n"

		/* 退出临界区 */
		"mov r0, #0\n"
		"msr basepri, r0\n"

		/* 恢复寄存器 */
		"ldmia sp!, {r3, r14}\n"

		/* 恢复新任务现场 */
		"ldr r1, [r3]\n"
		"ldr r0, [r1]\n"
		"ldmia r0!, {r4-r11}\n"
		"msr psp, r0\n"
		"isb\n"

		/* 启动新任务 */
		"bx r14\n"

		: /* 无输出操作数 */
		: "i" (configMAX_SYSCALL_INTERRUPT_PRIORITY) /* 输入操作数 */
		: "r0", "r1", "r2", "r3", "memory"	/* naked 函数中允许破坏调用暂存寄存器（r0-r3），不允许破坏r4 ~ r11
												高位调用者保存寄存器 */
	);
}
