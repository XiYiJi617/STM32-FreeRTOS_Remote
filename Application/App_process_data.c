#include "App_process_data.h"

//遥感数据结构体
Joystick_Struct joystick = {0,0,0,0};//摇杆那边的
Remote_Data remote_data = {0};//处理APP转换后的

//按键的微调值，和遥感不同
int16_t key_pit_offset = 0;//正值往前
int16_t key_roll_offset = 0;//正值往右

//记录遥感偏移量
int16_t thr_offset = 0;
int16_t yaw_offset = 0;
int16_t pit_offset = 0;
int16_t rol_offset = 0;

//校准遥感
void App_process_calibrate_joystick(void)
{
	key_pit_offset = 0;
	key_roll_offset = 0;
	//零偏校准,从遥感拿数据
    //多次读取求平均值
    int16_t thr_sum = 0;
	int16_t yaw_sum = 0;
	int16_t pit_sum = 0;
	int16_t rol_sum = 0;
	for(int i = 0;i < 10;i++)
	{
		App_process_joystick_data();
		thr_sum += joystick.thr - 0;
		yaw_sum += joystick.yaw - 500;
		pit_sum += joystick.pit - 500;
		rol_sum += joystick.rol - 500;
        vTaskDelay(10);
	}
	thr_offset += thr_sum / 10;
	yaw_offset += yaw_sum / 10;
	pit_offset += pit_sum / 10;
	rol_offset += rol_sum / 10;
}

void App_process_key_data(void)
{
	Key_type key = Int_key_get();
	if(key == KEY_UP)
	{
		key_pit_offset += 10;
	}
    else if(key == KEY_DOWN)
	{
		key_pit_offset -= 10;
	}
	else if(key == KEY_LEFT)
	{
		key_roll_offset -= 10;
	}
	else if(key == KEY_RIGHT)
	{
		key_roll_offset += 10;
	}
    else if(key == KEY_LEFT_X)
    {
        remote_data.shutdown = 1;
    }
    else if(key == KEY_RIGHT_X)
    {
        remote_data.fix_height = 1;
    }
    else if(key == KEY_RIGHT_X_LONG)
    {
        //校准遥感
        App_process_calibrate_joystick();
    }
}

void App_process_joystick_data(void)
{
	//进入临界区，防止未经处理的遥感数据被按键微调拿去使用，因为遥感按键同一个优先级
	taskENTER_CRITICAL();
	//读取摇杆数据
	Int_joystick_get(&joystick);
    //处理范围和极性，ADC值是0~4095，我们要0~1000便于计算
    joystick.thr = 1000 - joystick.thr * 1000 / 4095;
	joystick.yaw = 1000 - joystick.yaw * 1000 / 4095;
	joystick.pit = 1000 - joystick.pit * 1000 / 4095;
	joystick.rol = 1000 - joystick.rol * 1000 / 4095;
    //处理零偏移量
    joystick.thr -= thr_offset;
	joystick.yaw -= yaw_offset;
	joystick.pit -= pit_offset;
	joystick.rol -= rol_offset;
	//处理微调
	joystick.pit += key_pit_offset;
	joystick.rol += key_roll_offset;
	//限制
	joystick.thr = Com_limit(joystick.thr,0,1000);
	joystick.yaw = Com_limit(joystick.yaw,0,1000);
	joystick.pit = Com_limit(joystick.pit,0,1000);
	joystick.rol = Com_limit(joystick.rol,0,1000);
	//退出临界区
	taskEXIT_CRITICAL();

	//处理遥感数据
	remote_data.thr = joystick.thr;
	remote_data.yaw = joystick.yaw;
	remote_data.pit = joystick.pit;
	remote_data.rol = joystick.rol;
	//调试打印
	// debug_printf(":%d,%d,%d,%d\n",joystick.thr,joystick.yaw,joystick.pit,joystick.rol);
}
