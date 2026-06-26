//
// Created by a1807 on 2026/5/27.
//

#ifndef MY_RTOS_PROJDEFS_H
#define MY_RTOS_PROJDEFS_H

typedef void (*TaskFunction_t)( void * );

#define pdFALSE                     ( ( BaseType_t ) 0 )
#define pdTRUE                      ( ( BaseType_t ) 1 )

#define pdPASS                      ( pdTRUE )
#define pdFAIL                      ( pdFALSE )

#endif //MY_RTOS_PROJDEFS_H