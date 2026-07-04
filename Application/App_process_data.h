#ifndef APP_PROCESS_DATA_H
#define APP_PROCESS_DATA_H

#include "Int_key.h"
#include "Int_joystick.h"
#include "Com_debug.h"
#include "Com_tool.h"

typedef struct
{
	int16_t thr;
	int16_t yaw;
	int16_t pit;
	int16_t rol;
    uint8_t shutdown;
    uint8_t fix_height;
}Remote_Data;

//处理按键数据
void App_process_key_data(void);
//处理摇杆数据
void App_process_joystick_data(void);

#endif // APP_PROCESS_DATA_H
