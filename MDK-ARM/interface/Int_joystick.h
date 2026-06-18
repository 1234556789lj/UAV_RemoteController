#ifndef _INT_JOYSTICK_H_
#define _INT_JOYSTICK_H_

#include "adc.h"

typedef struct
{
    uint16_t thr;   // 油门
    uint16_t yaw;   // 偏航
    uint16_t roll;  // 横滚
    uint16_t pitch; // 俯仰

} Joystick_St;
/**
 * @brief 初始化摇杆，打开ADC
 */
void Int_Joystick_Init(void);

/**
 * @brief 读取ADC摇杆数据，保存到结构体中
 */
void Int_Joystick_Get(Joystick_St *joystick_st);

#endif // _INT_JOYSTICK_H_
