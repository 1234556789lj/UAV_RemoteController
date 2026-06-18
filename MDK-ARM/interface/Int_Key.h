#ifndef _INT_KEY_H_
#define _INT_KEY_H_
#include "main.h"
#include "freeRTOS.h"
#include "task.h"

// 定义按键枚举
typedef enum
{
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_LEFT_X,
    KEY_RIGHT_X,
    KEY_RIGHT_X_LONG

} KEY_VALUE;

KEY_VALUE GetKeyValue(void);

#endif
