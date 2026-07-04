#include "App_transmit_data.h"

extern Remote_Data remote_data;//拿遥感处理完后的正确遥感数据
uint8_t transmit_buff[TX_PLOAD_WIDTH]={0};//数据通道有效宽度，是帧头校验+数据+帧尾校验

//定义帧头校验位
#define FRAME_HEAD_1 'L'
#define FRAME_HEAD_2 'Y'
#define FRAME_HEAD_3 'Q'


void App_transmit_data(void)
{
	//调用SI24R1接口 发送数据
		//1.进入TX模式
		Int_SI24R1_TX_Mode();

        uint32_t sum = 0;//帧尾校验和
		//2.发送数据=>帧头校准3+校验位all
		transmit_buff[0] = FRAME_HEAD_1;
		transmit_buff[1] = FRAME_HEAD_2;
		transmit_buff[2] = FRAME_HEAD_3;

        //数据部分，高8位在前
        transmit_buff[3] = (remote_data.thr >> 8) & 0xFF;
		transmit_buff[4] = remote_data.thr & 0xFF;

		transmit_buff[5] = (remote_data.yaw >> 8) & 0xFF;
		transmit_buff[6] = remote_data.yaw & 0xFF;

		transmit_buff[7] = (remote_data.pit >> 8) & 0xFF;
		transmit_buff[8] = remote_data.pit & 0xFF;

		transmit_buff[9] = (remote_data.rol >> 8) & 0xFF;
		transmit_buff[10] = remote_data.rol & 0xFF;

        //进入临界区，这里有值的非一次赋值，需要加上临界区防止为赋完值被拿去使用
        taskENTER_CRITICAL();
		transmit_buff[11] = remote_data.shutdown;//关机指令
        remote_data.shutdown = 0;
		transmit_buff[12] = remote_data.fix_height;//定高指令
        remote_data.fix_height = 0;
        //退出临界区
        taskEXIT_CRITICAL();

		for(uint8_t i = 0;i < 13;i++)
        {
            sum += transmit_buff[i];
        }
        //高位在前
		transmit_buff[13] = (sum >> 24)& 0xFF;
        transmit_buff[14] = (sum >> 16)& 0xFF;
		transmit_buff[15] = (sum >> 8)& 0xFF;
		transmit_buff[16] = sum & 0xFF;

		debug_printf(":%d,%d,%d,%d,%d,%d\n",remote_data.thr,remote_data.yaw,remote_data.pit,remote_data.rol,remote_data.shutdown,remote_data.fix_height);
		Int_SI24R1_TxPacket(transmit_buff);
		//3.恢复到RX模式
		Int_SI24R1_RX_Mode();
		//6ms执行一次
}
