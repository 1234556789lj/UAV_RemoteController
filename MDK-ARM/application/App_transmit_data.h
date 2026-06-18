#ifndef __APP_TRANSMIT_DATA_H__
#define __APP_TRANSMIT_DATA_H__

#include "App_process_data.h"
#include "Int_SI24R1.h"
#include "FreeRTOS.h"
#include "task.h"

// 定义帧头校验3个字节
#define FRAME_HEAD_CHECK1 'w'
#define FRAME_HEAD_CHECK2 'r'
#define FRAME_HEAD_CHECK3 'j'
/**
 * @brief 打包手柄的数据发送给飞机
 */
void App_Transmit_Data(void);

#endif
