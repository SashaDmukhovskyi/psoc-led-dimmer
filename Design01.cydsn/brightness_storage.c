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
#include "brightness_storage.h"
#include "logger.h"

#define MIN_VALID_BRIGHTNESS 10u
#define MAX_VALID_BRIGHTNESS 995u

static const uint8 eepromStorage[Brightness_EEPROM_PHYSICAL_SIZE]
    __ALIGNED(CY_FLASH_SIZEOF_ROW) = {0u};


void BrightnessStorage_Init(uint16 *brightness)
{
    uint16 savedBrightness = 0u;
    cy_en_em_eeprom_status_t status;

    status = Brightness_EEPROM_Init((uint32)eepromStorage);

    if(status != CY_EM_EEPROM_SUCCESS)
    {
        LogMessage(
            LOG_LEVEL_ERROR,
            "EEPROM initialization failed"
        );

        return;
    }

    LogMessage(LOG_LEVEL_INFO, "EEPROM initialized");

    status = Cy_Em_EEPROM_Read(
        0u,
        &savedBrightness,
        sizeof(savedBrightness),
        &Brightness_EEPROM_context
    );

    if(status != CY_EM_EEPROM_SUCCESS)
    {
        LogMessage(
            LOG_LEVEL_ERROR,
            "EEPROM read failed"
        );

        return;
    }

    if((savedBrightness >= MIN_VALID_BRIGHTNESS) &&
       (savedBrightness <= MAX_VALID_BRIGHTNESS))
    {
        *brightness = savedBrightness;

        LogBrightness(
            LOG_LEVEL_INFO,
            "Brightness restored",
            *brightness
        );
    }
    else
    {
        LogMessage(
            LOG_LEVEL_DEBUG,
            "Using default brightness"
        );
    }
}


void BrightnessStorage_Save(uint16 brightness)
{
    cy_en_em_eeprom_status_t status;

    status = Cy_Em_EEPROM_Write(
        0u,
        &brightness,
        sizeof(brightness),
        &Brightness_EEPROM_context
    );

    if(status == CY_EM_EEPROM_SUCCESS)
    {
        LogBrightness(
            LOG_LEVEL_INFO,
            "Brightness saved",
            brightness
        );
    }
    else
    {
        LogMessage(
            LOG_LEVEL_ERROR,
            "Brightness save failed"
        );
    }
}
/* [] END OF FILE */
