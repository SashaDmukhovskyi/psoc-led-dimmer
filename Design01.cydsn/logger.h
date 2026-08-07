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

#define LOG_LEVEL_NONE    0u
#define LOG_LEVEL_ERROR   1u
#define LOG_LEVEL_WARNING 2u
#define LOG_LEVEL_INFO    3u
#define LOG_LEVEL_DEBUG   4u

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

void Logger_Start(void);
void Logger_Tick(uint32 elapsedMs);

void Logger_Print(
    uint8 level,
    const char *module,
    const char *format,
    ...
);

#define LOG_PRINT(level, module, format, ...) \
    Logger_Print(                             \
        level,                                \
        module,                               \
        format,                               \
        ##__VA_ARGS__                         \
    )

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
