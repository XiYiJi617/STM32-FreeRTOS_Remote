#ifndef COM_TOOL_H
#define COM_TOOL_H

#include "main.h"

//限幅函数，使遥感按键值在0~1000之间
int16_t Com_limit(int16_t value,int16_t min,int16_t max);

#endif // COM_TOOL_H
