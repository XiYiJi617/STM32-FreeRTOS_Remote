#ifndef INT_JOYSTICK_H
#define INT_JOYSTICK_H

#include "adc.h"

//油门，偏航，俯仰，横滚
typedef struct 
{
    int16_t thr;
    int16_t yaw;
    int16_t pit;
    int16_t rol;
} Joystick_Struct;

//初始化ADC，打开即可
void Int_joystick_init(void);

//获取摇杆数据
void Int_joystick_get(Joystick_Struct *joystick);

#endif // INT_JOYSTICK_H
