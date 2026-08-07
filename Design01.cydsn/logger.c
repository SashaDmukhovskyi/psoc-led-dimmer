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

/* Enable all supported logging levels in this module */
#define LOG_LEVEL LOG_LEVEL_DEBUG

#include "logger.h"

#include <stdarg.h>
#include <stdio.h>


/* Stores the application uptime used in log messages */
static uint32 loggerUptimeMs = 0u;


/**
 * @brief Converts a logging level into its one-letter representation.
 *
 * @param level Logging level to convert.
 *
 * @return Text representation of the selected logging level.
 */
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


/**
 * @brief Initializes UART logging and resets the uptime counter.
 */
void Logger_Start(void)
{
    /* Begin uptime measurement from zero */
    loggerUptimeMs = 0u;

    /* Initialize the UART component used for log transmission */
    Debug_UART_Start();
}


/**
 * @brief Updates the application uptime stored by the logger.
 *
 * @param elapsedMs Time elapsed since the previous update, in milliseconds.
 */
void Logger_Tick(uint32 elapsedMs)
{
    loggerUptimeMs += elapsedMs;
}


/**
 * @brief Formats a log message and transmits it through UART.
 *
 * @param level Logging level assigned to the message.
 * @param module Name of the module that generated the message.
 * @param format printf-compatible message format.
 * @param ... Values referenced by the format string.
 */
void Logger_Print(
    uint8 level,
    const char *module,
    const char *format,
    ...
)
{
    /* Stores the message created from the format string */
    char message[96];

    /* Stores the complete log entry sent through UART */
    char output[160];

    /* One-letter representation of the logging level */
    const char *levelName;

    /* Provides access to the variable arguments */
    va_list arguments;

    /* Convert the numeric logging level into text */
    levelName = Logger_GetLevelName(level);

    /* Build the message from the format string and its arguments */
    va_start(arguments, format);

    vsnprintf(
        message,
        sizeof(message),
        format,
        arguments
    );

    va_end(arguments);

    /* Add the level, uptime and module name to the message */
    snprintf(
        output,
        sizeof(output),
        "[%s](%lu)<%s>: %s\r\n",
        levelName,
        (unsigned long)loggerUptimeMs,
        module,
        message
    );

    /* Transmit the completed log entry */
    Debug_UART_UartPutString(output);
}

/* [] END OF FILE */