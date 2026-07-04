#ifndef APP_FREE_RTOS_TASK_H
#define APP_FREE_RTOS_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "Int_IP5305T.h"
#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "App_transmit_data.h"
#include "App_display.h"

void App_freeRTOS_start(void);

#endif // APP_FREE_RTOS_TASK_H
