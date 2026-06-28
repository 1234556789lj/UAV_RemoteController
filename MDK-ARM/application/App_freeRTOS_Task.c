#include "App_freeRTOS_Task.h"

// 使用宏定义代替电源任务栈大小，优先级和任务句柄
void Power_Task(void *pvParameters);
#define POWER_TASK_STACK_SIZE 128
// 任务优先级，数字越大优先级越高，4是最高优先级，0是最低优先级
#define POWER_TASK_PRIORITY 4
// 定义周期10s
#define POWER_TASK_PERIOD 10000
TaskHandle_t powerTaskHandle = NULL;

// 通信任务
void Com_Task(void *pvParameters);
#define COM_TASK_STACK_SIZE 128
#define COM_TASK_PRIORITY 3
#define COM_TASK_PERIOD 6
TaskHandle_t comTaskHandle = NULL;

// 按键任务
void Key_Task(void *pvParameters);
#define KEY_TASK_STACK_SIZE 128
#define KEY_TASK_PRIORITY 2
#define KEY_TASK_PERIOD 10
TaskHandle_t keyTaskHandle = NULL;

// 摇杆任务
void Joy_Task(void *pvParameters);
#define JOY_TASK_STACK_SIZE 128
#define JOY_TASK_PRIORITY 2
#define JOY_TASK_PERIOD 10
TaskHandle_t joyTaskHandle = NULL;

// OLED 显示任务
void OLED_Task(void *pvParameters);
#define OLED_TASK_STACK_SIZE 256
#define OLED_TASK_PRIORITY 1
#define OLED_TASK_PERIOD 50
TaskHandle_t oledTaskHandle = NULL;

void App_freeRTOS_Start(void)
{
    // 1.创建电源启动任务
    xTaskCreate(Power_Task, "Power Task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &powerTaskHandle);

    // 2.创建通信任务
    xTaskCreate(Com_Task, "Com Task", COM_TASK_STACK_SIZE, NULL, COM_TASK_PRIORITY, &comTaskHandle);

    // 3.创建按键任务
    xTaskCreate(Key_Task, "Key Task", KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &keyTaskHandle);

    // 4.创建摇杆任务
    xTaskCreate(Joy_Task, "Joy Task", JOY_TASK_STACK_SIZE, NULL, JOY_TASK_PRIORITY, &joyTaskHandle);

    // 5.创建 OLED 显示任务
    xTaskCreate(OLED_Task, "OLED Task", OLED_TASK_STACK_SIZE, NULL, OLED_TASK_PRIORITY, &oledTaskHandle);

    // 6.启动调度器
    vTaskStartScheduler();
}

// 创建电源管理任务
void Power_Task(void *pvParameters)
{
    // 获取当前系统时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        // 每十秒执行一次，使用vtaskdelayuntil更精确地控制时间
        vTaskDelayUntil(&xLastWakeTime, POWER_TASK_PERIOD);

        // 启动电源
        Int_IP5305T_Start();
        // debug_printf("Power Task is running...\n");
    }
}

// 按键任务
void Key_Task(void *pvParameters)
{
    // 获取当前系统时间
    TickType_t xLastWakeTime = xTaskGetTickCount();

    while (1)
    {
        // 统一处理数据
        App_Process_Key_Data();
        // 每十秒执行一次，使用vtaskdelayuntil更精确地控制时间
        vTaskDelayUntil(&xLastWakeTime, KEY_TASK_PERIOD);
    }
}

// 摇杆任务
void Joy_Task(void *pvParameters)
{
    // 获取当前系统时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    // 初始化摇杆数据
    Int_Joystick_Init();
    while (1)
    {
        // 统一处理数据
        App_Process_Joy_Data();

        // 每10ms执行一次，使用vtaskdelayuntil更精确地控制时间
        vTaskDelayUntil(&xLastWakeTime, JOY_TASK_PERIOD);
    }
}

// 通信任务
void Com_Task(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        // 发送遥控数据 + 接收遥测
        App_Transmit_Data();

        // 每6ms执行一次
        vTaskDelayUntil(&xLastWakeTime, COM_TASK_PERIOD);
    }
}

/* 遥测状态名称 */
static const char *flight_state_name(uint8_t s)
{
    switch (s)
    {
    case 0: return "IDLE";
    case 1: return "FLY";
    case 2: return "HOLD";
    case 3: return "FAIL";
    default: return "??";
    }
}

static const char *telem_status_name(Telem_Status s)
{
    switch (s)
    {
    case TELEM_OK:       return "OK ";
    case TELEM_TIMEOUT:  return "NO ";
    case TELEM_CRC_ERROR:return "ERR";
    default:             return "??";
    }
}

// OLED 显示任务 (50ms 刷新)
void OLED_Task(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    Int_OLED_Init();

    while (1)
    {
        const Telem_Data *t = App_GetTelemetry();
        Telem_Status ts = App_GetTelemStatus();
        extern Remote_Data remote_data;

        Int_OLED_Clear();

        /* ---- 第 0 行: 标题 ---- */
        Int_OLED_ShowString(0, 0, "  FLIGHT CONTROL     ");

        /* ---- 第 1 行: 信道 + 信号 ---- */
        Int_OLED_ShowString(0, 1, "CH:");
        Int_OLED_ShowNum(18, 1, CHANNEL_RF, 2);
        Int_OLED_ShowString(36, 1, "SIG:");
        Int_OLED_ShowString(66, 1, telem_status_name(ts));

        /* ---- 第 2 行: 遥控油门 + 偏航 ---- */
        Int_OLED_ShowString(0, 2, "THR:");
        Int_OLED_ShowNum(30, 2, remote_data.thr, 4);
        Int_OLED_ShowString(66, 2, "YAW:");
        Int_OLED_ShowNum(96, 2, remote_data.yaw, 4);

        /* ---- 第 3 行: 遥控俯仰 + 横滚 ---- */
        Int_OLED_ShowString(0, 3, "PIT:");
        Int_OLED_ShowNum(30, 3, remote_data.pitch, 4);
        Int_OLED_ShowString(66, 3, "ROL:");
        Int_OLED_ShowNum(96, 3, remote_data.roll, 4);

        /* ---- 第 4 行: 无人机姿态 (遥测) ---- */
        Int_OLED_ShowString(0, 4, "P:");
        Int_OLED_ShowFloat(12, 4, t->pitch * 0.01f, 2, 1);
        Int_OLED_ShowString(42, 4, "R:");
        Int_OLED_ShowFloat(54, 4, t->roll * 0.01f, 2, 1);
        Int_OLED_ShowString(84, 4, "Y:");
        Int_OLED_ShowFloat(96, 4, t->yaw * 0.01f, 2, 1);

        /* ---- 第 5 行: 高度 + 飞行状态 ---- */
        Int_OLED_ShowString(0, 5, "ALT:");
        if (t->altitude < 1000)
            Int_OLED_ShowNum(30, 5, t->altitude, 3);
        else
            Int_OLED_ShowNum(30, 5, t->altitude / 10, 4);
        Int_OLED_ShowString(54, 5, "mm");

        Int_OLED_ShowString(78, 5, flight_state_name(t->flight_state));

        /* ---- 第 6 行: 信道 + 信号 + 错误 ---- */
        Int_OLED_ShowString(0, 6, "E:");
        Int_OLED_ShowNum(18, 6, t->errors, 3);

        /* ---- 第 7 行: 提示 ---- */
        Int_OLED_ShowString(0, 7, "28 1Mbps            ");

        Int_OLED_Refresh();

        vTaskDelayUntil(&xLastWakeTime, OLED_TASK_PERIOD);
    }
}
