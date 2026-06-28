#include "Com_tool.h"

int16_t Com_Limit(int16_t value, int16_t max, int16_t min)
{
    if (value > max)
    {
        value = max;
    }
    else if (value < min)
    {
        value = min;
    }
    return value;
}
