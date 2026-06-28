#ifndef APP_FREERTOS_TASK_H
#define APP_FREERTOS_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "Int_IP5305T.h"
#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "App_transmit_data.h"
#include "App_receive_telemetry.h"
#include "Int_OLED.h"

// 启动freeRTOS操作系统
void App_freeRTOS_Start(void);

#endif // APP_FREERTOS_TASK_H
