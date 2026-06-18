#include "App_process_data.h"
// 创建摇杆结构体
Joystick_St joystick;
// 遥控器数据结构体
Remote_Data remote_data;

// 微调飞行姿态
int16_t key_pit_offset = 0; // 往前为正，往后为负，int16_t 范围 -32768~32767，刚才测试可知最大5000
int16_t key_rol_offset = 0; // 往右为正，左为负

// 记录平均偏移量的值
int16_t thr_offset = 0;
int16_t yaw_offset = 0;
int16_t pitch_offset = 0;
int16_t roll_offset = 0;

// 零偏校准函数
void App_calibrate_joystick(void)
{
    // 按键校准归零
    key_pit_offset = 0;
    key_rol_offset = 0;
    // 零偏校准实现，减去偏移的值，thr为0，yaw为500，pitch为500，roll为500
    // 多次读取平均值
    int16_t thr_sum = 0;
    int16_t yaw_sum = 0;
    int16_t pitch_sum = 0;
    int16_t roll_sum = 0;
    for (int i = 0; i < 10; i++)
    {
        App_Process_Joy_Data();
        thr_sum += joystick.thr - 0;
        yaw_sum += joystick.yaw - 500;
        pitch_sum += joystick.pitch - 500;
        roll_sum += joystick.roll - 500;
        vTaskDelay(10);
    }
    // 偏移累加
    thr_offset += thr_sum / 10;
    yaw_offset += yaw_sum / 10;
    pitch_offset += pitch_sum / 10;
    roll_offset += roll_sum / 10;
}
/**
 *@brief 处理按键数据，上下左右微调飞行姿态，左上短按关机，右上短按定高、长按校验摇杆
 */
void App_Process_Key_Data(void)
{
    KEY_VALUE key = GetKeyValue();
    if (key == KEY_UP)
    {
        // 往前飞，微调俯仰角加10
        key_pit_offset += 10;
    }
    else if (key == KEY_DOWN)
    {
        key_pit_offset -= 10;
    }
    else if (key == KEY_LEFT)
    {
        //
        key_rol_offset -= 10;
    }
    else if (key == KEY_RIGHT)
    {
        key_rol_offset += 10;
    }
    else if (key == KEY_LEFT_X)
    {
        // 左上短按关机
        remote_data.shutdown = 1;
    }
    else if (key == KEY_RIGHT_X)
    {
        // 短按定高
        remote_data.fix_height = 1;
    }
    else if (key == KEY_RIGHT_X_LONG)
    {
        // 长按零偏校准摇杆，thr为0，yaw为500，pitch为500，roll为500
        App_calibrate_joystick();
    }
}

void App_Process_Joy_Data(void)
{
    // 因为按键和摇杆优先级一样，可能会在处理摇杆任务时被切到按键任务，会导致摇杆任务数据处理不完全
    // 使用freertos的临界区来保护不会被打断
    taskENTER_CRITICAL();
    // 获取摇杆任务
    Int_Joystick_Get(&joystick);
    // 处理范围和极性，使用范围0-1000，ADC采集到的范围，0-4095，极性反转，0-1000，4095-0
    joystick.thr = 1000 - (joystick.thr * 1000) / 4095;
    joystick.yaw = 1000 - (joystick.yaw * 1000) / 4095;
    joystick.pitch = 1000 - (joystick.pitch * 1000) / 4095;
    joystick.roll = 1000 - (joystick.roll * 1000) / 4095;

    // 零偏校准
    joystick.thr -= thr_offset;
    joystick.yaw -= yaw_offset;
    joystick.pitch -= pitch_offset;
    joystick.roll -= roll_offset;

    // 按键微调
    joystick.pitch += key_pit_offset;
    joystick.roll += key_rol_offset;

    // 计算可以超出范围，限制在0-1000
    joystick.thr = Com_Limit(joystick.thr, 1000, 0);
    joystick.yaw = Com_Limit(joystick.yaw, 1000, 0);
    joystick.pitch = Com_Limit(joystick.pitch, 1000, 0);
    joystick.roll = Com_Limit(joystick.roll, 1000, 0);

    // 退出临界区
    taskEXIT_CRITICAL();

    // 将摇杆数据赋值到遥控器结构体
    remote_data.thr = joystick.thr;
    remote_data.yaw = joystick.yaw;
    remote_data.pitch = joystick.pitch;
    remote_data.roll = joystick.roll;
}
