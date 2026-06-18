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

    // 5.启动调度器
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
        // 发送遥控数据
        App_Transmit_Data();

        // 每6ms执行一次
        vTaskDelayUntil(&xLastWakeTime, COM_TASK_PERIOD);
    }
}
