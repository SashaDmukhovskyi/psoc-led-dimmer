/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "brightness_storage.h"

#define LOG_LEVEL LOG_LEVEL_DEBUG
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
        LOG_ERROR(
            "EEPROM",
            "Initialization failed"
        );

        return;
    }

    LOG_INFO(
        "EEPROM",
        "Initialized"
    );

    status = Cy_Em_EEPROM_Read(
        0u,
        &savedBrightness,
        sizeof(savedBrightness),
        &Brightness_EEPROM_context
    );

    if(status != CY_EM_EEPROM_SUCCESS)
    {
        LOG_ERROR(
            "EEPROM",
            "Read failed"
        );

        return;
    }

    if((savedBrightness >= MIN_VALID_BRIGHTNESS) &&
       (savedBrightness <= MAX_VALID_BRIGHTNESS))
    {
        *brightness = savedBrightness;

        LOG_INFO(
            "EEPROM",
            "Brightness restored: %u",
            (unsigned int)*brightness
        );
    }
    else
    {
        LOG_DEBUG(
            "EEPROM",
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
        LOG_INFO(
            "EEPROM",
            "Brightness saved: %u",
            (unsigned int)brightness
        );
    }
    else
    {
        LOG_ERROR(
            "EEPROM",
            "Brightness save failed"
        );
    }
}

/* [] END OF FILE */