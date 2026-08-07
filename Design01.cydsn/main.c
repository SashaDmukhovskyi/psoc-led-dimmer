/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "project.h"
#include <stdio.h>

const uint8 eepromStorage[Brightness_EEPROM_PHYSICAL_SIZE]
    __ALIGNED(CY_FLASH_SIZEOF_ROW) = {0u};

#define LOG_LEVEL_ERROR 1u
#define LOG_LEVEL_INFO  2u
#define LOG_LEVEL_DEBUG 3u

#define ACTIVE_LOG_LEVEL LOG_LEVEL_DEBUG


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


int main(void)
{
    uint8 lampState = 0u;
    uint8 currentButtonState = 1u;
    uint8 previousButtonState = 1u;
    uint8 ecoMode = 0u;
    uint8 clickCount = 0u;
    uint16 clickTimerMs = 0u;
    uint16 pressTimerMs = 0u;
    uint8 longPressActive = 0u;
    uint16 brightness = 500u;
    uint16 savedBrightness = 0u;
    uint8 brightnessIncreasing = 1u;

    cy_en_em_eeprom_status_t eepromStatus;

    CyGlobalIntEnable;

    PWM_LED_Start();
    Debug_UART_Start();

    LogMessage(LOG_LEVEL_INFO, "System started");

    eepromStatus = Brightness_EEPROM_Init((uint32)eepromStorage);

    if(eepromStatus == CY_EM_EEPROM_SUCCESS)
    {
        LogMessage(LOG_LEVEL_INFO, "EEPROM initialized");

        eepromStatus = Cy_Em_EEPROM_Read(
            0u,
            &savedBrightness,
            sizeof(savedBrightness),
            &Brightness_EEPROM_context
        );

        if(eepromStatus == CY_EM_EEPROM_SUCCESS)
        {
            if((savedBrightness >= 10u) &&
               (savedBrightness <= 995u))
            {
                brightness = savedBrightness;

                LogBrightness(
                    LOG_LEVEL_INFO,
                    "Brightness restored",
                    brightness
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
        else
        {
            LogMessage(
                LOG_LEVEL_ERROR,
                "EEPROM read failed"
            );
        }
    }
    else
    {
        LogMessage(
            LOG_LEVEL_ERROR,
            "EEPROM initialization failed"
        );
    }


    for(;;)
    {
        currentButtonState = Button_Read();


        /*
         * Button released
         */
        if((currentButtonState == 1u) &&
           (previousButtonState == 0u))
        {
            if(longPressActive == 1u)
            {
                eepromStatus = Cy_Em_EEPROM_Write(
                    0u,
                    &brightness,
                    sizeof(brightness),
                    &Brightness_EEPROM_context
                );

                if(eepromStatus == CY_EM_EEPROM_SUCCESS)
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

                LogMessage(
                    LOG_LEVEL_DEBUG,
                    "Long press finished"
                );

                longPressActive = 0u;
                clickCount = 0u;
                clickTimerMs = 0u;
            }
            else
            {
                clickCount++;
                LogMessage(LOG_LEVEL_DEBUG, "Short click detected");
            }
        }


        /*
         * Double-click timer
         */
        if(clickCount == 1u)
        {
            clickTimerMs += 10u;
        }


        /*
         * Double click: toggle Eco mode
         */
        if(clickCount == 2u)
        {
            lampState = 1u;
            ecoMode = !ecoMode;

            if(ecoMode == 1u)
            {
                LogMessage(
                    LOG_LEVEL_INFO,
                    "Eco mode enabled"
                );
            }
            else
            {
                LogMessage(
                    LOG_LEVEL_INFO,
                    "Eco mode disabled"
                );

                LogBrightness(
                    LOG_LEVEL_DEBUG,
                    "Normal brightness",
                    brightness
                );
            }

            clickCount = 0u;
            clickTimerMs = 0u;
        }


        /*
         * Single click: toggle lamp
         */
        if((clickCount == 1u) &&
           (clickTimerMs >= 300u))
        {
            lampState = !lampState;
            ecoMode = 0u;

            if(lampState == 1u)
            {
                LogMessage(LOG_LEVEL_INFO, "Lamp ON");

                LogBrightness(
                    LOG_LEVEL_DEBUG,
                    "Current brightness",
                    brightness
                );
            }
            else
            {
                LogMessage(LOG_LEVEL_INFO, "Lamp OFF");
            }

            clickCount = 0u;
            clickTimerMs = 0u;
        }


        /*
         * Measure how long the button is held
         */
        if(currentButtonState == 0u)
        {
            pressTimerMs += 10u;
        }
        else
        {
            pressTimerMs = 0u;
        }


        /*
         * Start long press
         */
        if((pressTimerMs >= 1000u) &&
           (longPressActive == 0u))
        {
            longPressActive = 1u;
            lampState = 1u;
            ecoMode = 0u;

            LogMessage(
                LOG_LEVEL_DEBUG,
                "Long press started"
            );
        }


        /*
         * Smooth brightness adjustment
         */
        if((longPressActive == 1u) &&
           (currentButtonState == 0u))
        {
            if(brightnessIncreasing == 1u)
            {
                if(brightness < 995u)
                {
                    brightness += 5u;
                }
                else
                {
                    brightnessIncreasing = 0u;

                    LogMessage(
                        LOG_LEVEL_DEBUG,
                        "Maximum brightness reached"
                    );
                }
            }
            else
            {
                if(brightness > 10u)
                {
                    brightness -= 5u;
                }
                else
                {
                    brightnessIncreasing = 1u;

                    LogMessage(
                        LOG_LEVEL_DEBUG,
                        "Minimum brightness reached"
                    );
                }
            }
        }


        /*
         * Apply current LED state
         */
        if(lampState == 0u)
        {
            PWM_LED_WriteCompare(0u);
        }
        else if(ecoMode == 1u)
        {
            PWM_LED_WriteCompare(100u);
        }
        else
        {
            PWM_LED_WriteCompare(brightness);
        }


        previousButtonState = currentButtonState;

        CyDelay(10u);
    }
}

/* [] END OF FILE */