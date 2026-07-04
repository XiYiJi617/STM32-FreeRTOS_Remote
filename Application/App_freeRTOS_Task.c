#include "App_freeRTOS_Task.h"


//电源任务
void power_task(void *pvParameters);
#define POWER_TASK_STACK_SIZE 128
//最高优先级
#define POWER_TASK_PRIORITY 4
TaskHandle_t power_task_handle;
#define POWER_TASK_PERIOD 10000

//通讯任务
void com_task(void *pvParameters);
#define COM_TASK_STACK_SIZE 128
#define COM_TASK_PRIORITY 3
TaskHandle_t com_task_handle;
#define COM_TASK_PERIOD 6

//按键任务
void key_task(void *pvParameters);
#define KEY_TASK_STACK_SIZE 128
#define KEY_TASK_PRIORITY 2
TaskHandle_t key_task_handle;
#define KEY_TASK_PERIOD 20

//摇杆任务
void joy_task(void *pvParameters);
#define JOY_TASK_STACK_SIZE 128
#define JOY_TASK_PRIORITY 2//跟按键一个优先级
TaskHandle_t joy_task_handle;
#define JOY_TASK_PERIOD 20

// 屏幕任务
void oled_task(void *pvParameters);
#define OLED_TASK_STACK_SIZE 128
#define OLED_TASK_PRIORITY 1
TaskHandle_t oled_task_handle;
#define OLED_TASK_PERIOD 100

void App_freeRTOS_start(void)
{
	//1.创建任务
    xTaskCreate(power_task,"power_task",POWER_TASK_STACK_SIZE,NULL,POWER_TASK_PRIORITY,&power_task_handle);
	xTaskCreate(com_task,"com_task",COM_TASK_STACK_SIZE,NULL,COM_TASK_PRIORITY,&com_task_handle);
	xTaskCreate(key_task,"key_task",KEY_TASK_STACK_SIZE,NULL,KEY_TASK_PRIORITY,&key_task_handle);
	xTaskCreate(joy_task,"joy_task",JOY_TASK_STACK_SIZE,NULL,JOY_TASK_PRIORITY,&joy_task_handle);
	xTaskCreate(oled_task,"oled_task",OLED_TASK_STACK_SIZE,NULL,OLED_TASK_PRIORITY,&oled_task_handle);
    //2.启动任务调度
	vTaskStartScheduler();
}

//电源任务
void power_task(void *pvParameters)
{
	TickType_t xLastWakeTime;
	xLastWakeTime = xTaskGetTickCount();
	while(1)
	{
		//10s执行一次，防止自动关机
		vTaskDelayUntil(&xLastWakeTime,POWER_TASK_PERIOD);
		//启动电源
		Int_IP5305T_start();
	}
}

//按键任务
void key_task(void *pvParameters)
{
	TickType_t xLastWakeTime;
	xLastWakeTime = xTaskGetTickCount();
	while(1)
	{
		App_process_key_data();
		vTaskDelayUntil(&xLastWakeTime,KEY_TASK_PERIOD);
	}
}

//摇杆任务
void joy_task(void *pvParameters)
{
	TickType_t xLastWakeTime;
	xLastWakeTime = xTaskGetTickCount();
	//初始化ADC
	Int_joystick_init();
	while(1)
	{
		App_process_joystick_data();
		vTaskDelayUntil(&xLastWakeTime,JOY_TASK_PERIOD);
	}
}


//通讯任务
void com_task(void *pvParameters)
{
	TickType_t xLastWakeTime;
	xLastWakeTime = xTaskGetTickCount();
	while(1)
	{
		App_transmit_data();
		vTaskDelayUntil(&xLastWakeTime,COM_TASK_PERIOD);
	}
}

void oled_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    App_display_init();

    while (1)
    {
        App_display_show();

        vTaskDelayUntil(&xLastWakeTime, OLED_TASK_PERIOD);
    }
}
