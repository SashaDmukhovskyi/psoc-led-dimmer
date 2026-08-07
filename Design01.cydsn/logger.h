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

#define LOG_LEVEL_ERROR 1u
#define LOG_LEVEL_INFO  2u
#define LOG_LEVEL_DEBUG 3u

void Logger_Start(void);
void LogMessage(uint8 level, const char *message);
void LogBrightness(uint8 level, const char *message, uint16 value);

#endif
/* [] END OF FILE */
