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
#ifndef BRIGHTNESS_STORAGE_H
#define BRIGHTNESS_STORAGE_H

#include "project.h"


/**
 * @brief Initializes brightness storage and restores the saved value.
 *
 * The supplied brightness remains unchanged if EEPROM initialization
 * fails, reading fails or the stored value is outside the valid range.
 *
 * @param[in,out] brightness Current brightness that may be replaced
 *                           with the value restored from EEPROM.
 */
void BrightnessStorage_Init(uint16 *brightness);


/**
 * @brief Saves the current brightness value to EEPROM.
 *
 * @param[in] brightness Brightness value to store.
 */
void BrightnessStorage_Save(uint16 brightness);

#endif
/* [] END OF FILE */