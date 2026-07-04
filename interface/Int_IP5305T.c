#include "Int_IP5305T.h"

//周期开启开关PB15，防止自动关机，按下100ms左右默认单按
void Int_IP5305T_start(void)
{
	HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET);
    vTaskDelay(100);
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);
}
