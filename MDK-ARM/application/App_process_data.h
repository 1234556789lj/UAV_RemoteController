#ifndef APP_PROCESS_DATA_H
#define APP_PROCESS_DATA_H

#include "Int_joystick.h"
#include "Int_Key.h"
#include "Com_debug.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Com_tool.h"

typedef struct
{
    uint16_t thr;
    uint16_t yaw;
    uint16_t pitch;
    uint16_t roll;
    uint8_t shutdown;
    uint8_t fix_height;
} Remote_Data;

void App_Process_Key_Data(void);

void App_Process_Joy_Data(void);

#endif
