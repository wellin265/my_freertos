//
// Created by a1807 on 2026/5/30.
//

#ifndef MY_RTOS_PORTABLE_H
#define MY_RTOS_PORTABLE_H

#include "portmacro.h"


StackType_t *pxPortInitialiseStack( StackType_t *pxTopOfStack, TaskFunction_t pxCode, void *pvParameters );
BaseType_t xPortStartScheduler( void );

#endif //MY_RTOS_PORTABLE_H