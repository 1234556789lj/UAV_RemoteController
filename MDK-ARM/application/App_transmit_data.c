#include "App_transmit_data.h"
#include "App_receive_telemetry.h"

// 遥控器数据结构体和通信缓冲区
extern Remote_Data remote_data;
uint8_t com_buff[TX_PLOAD_WIDTH] = {0};

void App_Transmit_Data(void)
{
    // 1. 进入 TX 模式
    Int_SI24R1_TX_Mode();

    // 2. 准备发送数据
    com_buff[0] = FRAME_HEAD_CHECK1;
    com_buff[1] = FRAME_HEAD_CHECK2;
    com_buff[2] = FRAME_HEAD_CHECK3;

    com_buff[3] = (remote_data.thr >> 8) & 0xFF;
    com_buff[4] = remote_data.thr & 0xFF;

    com_buff[5] = (remote_data.yaw >> 8) & 0xFF;
    com_buff[6] = remote_data.yaw & 0xFF;

    com_buff[7] = (remote_data.pitch >> 8) & 0xFF;
    com_buff[8] = remote_data.pitch & 0xFF;

    com_buff[9]  = (remote_data.roll >> 8) & 0xFF;
    com_buff[10] = remote_data.roll & 0xFF;

    // 关机和定高 (临界区保护)
    taskENTER_CRITICAL();
    com_buff[11] = remote_data.shutdown & 0xFF;
    remote_data.shutdown = 0;
    com_buff[12] = remote_data.fix_height & 0xFF;
    remote_data.fix_height = 0;
    taskEXIT_CRITICAL();

    // 校验和
    uint32_t checksum = 0;
    for (uint8_t i = 0; i < 13; i++)
    {
        checksum += com_buff[i];
    }
    com_buff[13] = (checksum >> 24) & 0xFF;
    com_buff[14] = (checksum >> 16) & 0xFF;
    com_buff[15] = (checksum >> 8) & 0xFF;
    com_buff[16] = checksum & 0xFF;

    // 3. 发送控制数据
    Int_SI24R1_TxPacket(com_buff);

    // 4. 切到 RX 模式，接收无人机回传的遥测
    Int_SI24R1_RX_Mode();
    App_Receive_Telemetry();

    // debug_printf(":%d,%d,%d,%d,%d,%d\n", remote_data.thr, remote_data.yaw, remote_data.pitch, remote_data.roll, remote_data.shutdown, remote_data.fix_height);
}
