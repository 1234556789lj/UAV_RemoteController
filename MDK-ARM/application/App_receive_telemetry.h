#ifndef __APP_RECEIVE_TELEMETRY_H
#define __APP_RECEIVE_TELEMETRY_H

#include "Int_SI24R1.h"
#include "FreeRTOS.h"
#include "task.h"

/* 遥测数据结构（与无人机 com_config.h 中 Telemetry_Data 对应） */
typedef struct
{
    int16_t  pitch;        /* 俯仰角 * 100 */
    int16_t  roll;         /* 横滚角 * 100 */
    int16_t  yaw;          /* 偏航角 * 100 */
    uint16_t altitude;     /* 高度 mm */
    uint8_t  flight_state; /* 飞行状态 */
    uint8_t  errors;       /* 错误计数 */
} Telem_Data;

/* 通信状态 */
typedef enum
{
    TELEM_OK = 0,
    TELEM_TIMEOUT = 1,
    TELEM_CRC_ERROR = 2,
} Telem_Status;

/**
 * @brief 接收无人机回传的遥测数据
 * @note 在发送完控制数据后调用，轮询 SI24R1 等待遥测
 * @return 接收状态
 */
Telem_Status App_Receive_Telemetry(void);

/**
 * @brief 获取最新遥测数据（供 OLED 任务使用）
 */
const Telem_Data *App_GetTelemetry(void);

/**
 * @brief 获取通信状态（供 OLED 显示信号强度）
 */
Telem_Status App_GetTelemStatus(void);

#endif
