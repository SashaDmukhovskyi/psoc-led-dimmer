/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "brightness_storage.h"

/* Enable debug messages and all higher-priority log levels */
#define LOG_LEVEL LOG_LEVEL_DEBUG
#include "logger.h"

/* Lowest brightness value accepted from EEPROM */
#define MIN_VALID_BRIGHTNESS 10u

/* Highest brightness value accepted from EEPROM */
#define MAX_VALID_BRIGHTNESS 995u


/*
 * Flash memory area used by the Emulated EEPROM component.
 * The array is aligned to the size of a physical flash row.
 */
static const uint8 eepromStorage[Brightness_EEPROM_PHYSICAL_SIZE]
    __ALIGNED(CY_FLASH_SIZEOF_ROW) = {0u};


/**
 * @brief Initializes EEPROM storage and restores the saved brightness.
 *
 * The value passed through brightness remains unchanged when EEPROM
 * initialization fails, reading fails or the saved value is invalid.
 *
 * @param[in,out] brightness Current brightness that may be replaced
 *                           with the value restored from EEPROM.
 */
void BrightnessStorage_Init(uint16 *brightness)
{
    /* Stores the brightness value read from EEPROM */
    uint16 savedBrightness = 0u;

    /* Stores the result returned by EEPROM operations */
    cy_en_em_eeprom_status_t status;

    /* Initialize Emulated EEPROM using the allocated flash area */
    status = Brightness_EEPROM_Init((uint32)eepromStorage);

    if(status != CY_EM_EEPROM_SUCCESS)
    {
        LOG_ERROR(
            "EEPROM",
            "Initialization failed"
        );

        /* Keep the brightness value supplied by the caller */
        return;
    }

    LOG_INFO(
        "EEPROM",
        "Initialized"
    );

    /* Read the saved brightness from EEPROM offset zero */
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

        /* Keep the brightness value supplied by the caller */
        return;
    }

    /* Accept only values supported by the lamp controller */
    if((savedBrightness >= MIN_VALID_BRIGHTNESS) &&
       (savedBrightness <= MAX_VALID_BRIGHTNESS))
    {
        /* Replace the current brightness with the restored value */
        *brightness = savedBrightness;

        LOG_INFO(
            "EEPROM",
            "Brightness restored: %u",
            (unsigned int)*brightness
        );
    }
    else
    {
        /* Continue using the default brightness selected by the caller */
        LOG_DEBUG(
            "EEPROM",
            "Using default brightness"
        );
    }
}


/**
 * @brief Saves the current brightness value to EEPROM.
 *
 * @param[in] brightness Brightness value to store.
 */
void BrightnessStorage_Save(uint16 brightness)
{
    /* Stores the result returned by the EEPROM write operation */
    cy_en_em_eeprom_status_t status;

    /* Write the brightness value to EEPROM offset zero */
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