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
#ifndef LOGGER_H
#define LOGGER_H

#include "project.h"

/* Disable all log messages */
#define LOG_LEVEL_NONE    0u

/* Enable only error messages */
#define LOG_LEVEL_ERROR   1u

/* Enable error and warning messages */
#define LOG_LEVEL_WARNING 2u

/* Enable error, warning and informational messages */
#define LOG_LEVEL_INFO    3u

/* Enable all messages, including debug information */
#define LOG_LEVEL_DEBUG   4u

/*
 * Use the informational level by default.
 * A source file can override this value by defining LOG_LEVEL
 * before including logger.h.
 */
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif


/**
 * @brief Initializes the UART logger.
 *
 * Starts the UART component and resets the logger uptime counter.
 */
void Logger_Start(void);


/**
 * @brief Updates the uptime included in log messages.
 *
 * @param[in] elapsedMs Time elapsed since the previous update,
 *                      in milliseconds.
 */
void Logger_Tick(uint32 elapsedMs);


/**
 * @brief Formats and transmits a log message through UART.
 *
 * @param[in] level Logging level assigned to the message.
 * @param[in] module Name of the module that generated the message.
 * @param[in] format printf-compatible message format.
 * @param[in] ... Optional values referenced by the format string.
 */
void Logger_Print(
    uint8 level,
    const char *module,
    const char *format,
    ...
);


/*
 * Forward a message and its optional formatting arguments
 * to the logger implementation.
 */
#define LOG_PRINT(level, module, format, ...) \
    Logger_Print(                             \
        level,                                \
        module,                               \
        format,                               \
        ##__VA_ARGS__                         \
    )


/*
 * Compile LOG_ERROR calls only when error logging is enabled.
 * Otherwise, replace each call with an empty operation.
 */
#if LOG_LEVEL >= LOG_LEVEL_ERROR
#define LOG_ERROR(module, format, ...) \
    LOG_PRINT(                         \
        LOG_LEVEL_ERROR,               \
        module,                        \
        format,                        \
        ##__VA_ARGS__                   \
    )
#else
#define LOG_ERROR(module, format, ...) ((void)0)
#endif


/*
 * Compile LOG_WARNING calls only when warning logging is enabled.
 * Otherwise, replace each call with an empty operation.
 */
#if LOG_LEVEL >= LOG_LEVEL_WARNING
#define LOG_WARNING(module, format, ...) \
    LOG_PRINT(                           \
        LOG_LEVEL_WARNING,               \
        module,                          \
        format,                          \
        ##__VA_ARGS__                     \
    )
#else
#define LOG_WARNING(module, format, ...) ((void)0)
#endif


/*
 * Compile LOG_INFO calls only when informational logging is enabled.
 * Otherwise, replace each call with an empty operation.
 */
#if LOG_LEVEL >= LOG_LEVEL_INFO
#define LOG_INFO(module, format, ...) \
    LOG_PRINT(                       \
        LOG_LEVEL_INFO,              \
        module,                      \
        format,                      \
        ##__VA_ARGS__                 \
    )
#else
#define LOG_INFO(module, format, ...) ((void)0)
#endif


/*
 * Compile LOG_DEBUG calls only when debug logging is enabled.
 * Otherwise, replace each call with an empty operation.
 */
#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#define LOG_DEBUG(module, format, ...) \
    LOG_PRINT(                        \
        LOG_LEVEL_DEBUG,              \
        module,                       \
        format,                       \
        ##__VA_ARGS__                  \
    )
#else
#define LOG_DEBUG(module, format, ...) ((void)0)
#endif

#endif
/* [] END OF FILE */