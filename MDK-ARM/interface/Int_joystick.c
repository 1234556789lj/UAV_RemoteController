#include "Int_joystick.h"

uint16_t adc_buff[4] = {0};

void Int_Joystick_Init(void)
{
    // 使用hal库打开adc
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buff, 4);
}

/**
 * @brief 读取ADC摇杆数据，保存到结构体中
 * @param joystick_st 摇杆数据结构体指针
 *
 * dma不依赖CPU会直接把数据存储到adc_buff中
 */
void Int_Joystick_Get(Joystick_St *joystick_st)
{
    joystick_st->thr = adc_buff[0];
    joystick_st->yaw = adc_buff[1];
    joystick_st->pitch = adc_buff[2];
    joystick_st->roll = adc_buff[3];
}
