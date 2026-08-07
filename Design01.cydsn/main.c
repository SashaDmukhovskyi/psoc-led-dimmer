/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "project.h"
#include "logger.h"
#include "brightness_storage.h"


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
    uint8 brightnessIncreasing = 1u;

    CyGlobalIntEnable;

    PWM_LED_Start();
    Logger_Start();

    LogMessage(LOG_LEVEL_INFO, "System started");

    BrightnessStorage_Init(&brightness);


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
                BrightnessStorage_Save(brightness);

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

                LogMessage(
                    LOG_LEVEL_DEBUG,
                    "Short click detected"
                );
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
                LogMessage(
                    LOG_LEVEL_INFO,
                    "Lamp ON"
                );

                LogBrightness(
                    LOG_LEVEL_DEBUG,
                    "Current brightness",
                    brightness
                );
            }
            else
            {
                LogMessage(
                    LOG_LEVEL_INFO,
                    "Lamp OFF"
                );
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