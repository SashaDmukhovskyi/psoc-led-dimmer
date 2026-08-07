/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/
#define LOG_LEVEL LOG_LEVEL_DEBUG

#include "logger.h"

#include <stdarg.h>
#include <stdio.h>


static uint32 loggerUptimeMs = 0u;


static const char *Logger_GetLevelName(uint8 level)
{
    if(level == LOG_LEVEL_ERROR)
    {
        return "E";
    }

    if(level == LOG_LEVEL_WARNING)
    {
        return "W";
    }

    if(level == LOG_LEVEL_INFO)
    {
        return "I";
    }

    return "D";
}


void Logger_Start(void)
{
    loggerUptimeMs = 0u;
    Debug_UART_Start();
}


void Logger_Tick(uint32 elapsedMs)
{
    loggerUptimeMs += elapsedMs;
}


void Logger_Print(
    uint8 level,
    const char *module,
    const char *format,
    ...
)
{
    char message[96];
    char output[160];
    const char *levelName;
    va_list arguments;

    levelName = Logger_GetLevelName(level);

    va_start(arguments, format);

    vsnprintf(
        message,
        sizeof(message),
        format,
        arguments
    );

    va_end(arguments);

    snprintf(
        output,
        sizeof(output),
        "[%s](%lu)<%s>: %s\r\n",
        levelName,
        (unsigned long)loggerUptimeMs,
        module,
        message
    );

    Debug_UART_UartPutString(output);
}
/* [] END OF FILE */
