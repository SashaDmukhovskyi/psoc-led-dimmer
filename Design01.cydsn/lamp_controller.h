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
#ifndef LAMP_CONTROLLER_H
#define LAMP_CONTROLLER_H

#include "project.h"


/**
 * @brief Initializes the lamp controller.
 *
 * Resets the internal controller state, starts PWM and restores
 * the previously saved brightness value.
 */
void LampController_Init(void);


/**
 * @brief Performs one lamp controller update.
 *
 * Processes button events, operating modes and brightness adjustment,
 * then applies the required output to the LED.
 */
void LampController_Update(void);

#endif
/* [] END OF FILE */