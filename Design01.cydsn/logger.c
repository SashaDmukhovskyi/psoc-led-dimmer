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
#include "logger.h"
#include <stdio.h>

#define ACTIVE_LOG_LEVEL LOG_LEVEL_DEBUG


void Logger_Start(void)
{
    Debug_UART_Start();
}


void LogMessage(uint8 level, const char *message)
{
    if(level <= ACTIVE_LOG_LEVEL)
    {
        if(level == LOG_LEVEL_ERROR)
        {
            Debug_UART_UartPutString("[ERROR] ");
        }
        else if(level == LOG_LEVEL_INFO)
        {
            Debug_UART_UartPutString("[INFO] ");
        }
        else
        {
            Debug_UART_UartPutString("[DEBUG] ");
        }

        Debug_UART_UartPutString(message);
        Debug_UART_UartPutString("\r\n");
    }
}


void LogBrightness(uint8 level, const char *message, uint16 value)
{
    char buffer[64];

    sprintf(
        buffer,
        "%s: %u",
        message,
        (unsigned int)value
    );

    LogMessage(level, buffer);
}
/* [] END OF FILE */
