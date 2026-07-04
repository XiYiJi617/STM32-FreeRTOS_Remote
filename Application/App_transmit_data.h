#ifndef APP_TRANSMIT_DATA_H
#define APP_TRANSMIT_DATA_H

#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "FreeRTOS.h"
#include "task.h"

//遥控数据打包发送给飞机
void App_transmit_data(void);

#endif // APP_TRANSMIT_DATA_H
