#include "Int_joystick.h"

uint16_t adc_buff[4] = {0};
void Int_joystick_init(void)
{
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buff, 4);
}

//遥感数据存到了buff里，此函数读出放在结构体里，此时读到的还是AD值
void Int_joystick_get(Joystick_Struct *joystick)
{
    joystick->thr = adc_buff[0];
    joystick->yaw = adc_buff[1];
    joystick->pit = adc_buff[2];
    joystick->rol = adc_buff[3];

}
