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
#include "lamp_controller.h"
#include "brightness_storage.h"
#include "logger.h"

#define LOOP_DELAY_MS          10u
#define CLICK_TIMEOUT_MS       300u
#define LONG_PRESS_TIMEOUT_MS  1000u

#define ECO_BRIGHTNESS         100u
#define DEFAULT_BRIGHTNESS     500u
#define MIN_BRIGHTNESS         10u
#define MAX_BRIGHTNESS         995u
#define BRIGHTNESS_STEP        5u


static uint8 lampState;
static uint8 currentButtonState;
static uint8 previousButtonState;
static uint8 ecoMode;
static uint8 clickCount;
static uint16 clickTimerMs;
static uint16 pressTimerMs;
static uint8 longPressActive;
static uint16 brightness;
static uint8 brightnessIncreasing;


static void HandleButtonRelease(void);
static void UpdateClickTimer(void);
static void HandleDoubleClick(void);
static void HandleSingleClick(void);
static void UpdatePressTimer(void);
static void StartLongPress(void);
static void UpdateBrightness(void);
static void ApplyLedOutput(void);


void LampController_Init(void)
{
    lampState = 0u;
    currentButtonState = 1u;
    previousButtonState = 1u;
    ecoMode = 0u;
    clickCount = 0u;
    clickTimerMs = 0u;
    pressTimerMs = 0u;
    longPressActive = 0u;
    brightness = DEFAULT_BRIGHTNESS;
    brightnessIncreasing = 1u;

    PWM_LED_Start();

    BrightnessStorage_Init(&brightness);

    ApplyLedOutput();

    LogMessage(
        LOG_LEVEL_INFO,
        "Lamp controller initialized"
    );
}


void LampController_Update(void)
{
    currentButtonState = Button_Read();

    HandleButtonRelease();
    UpdateClickTimer();
    HandleDoubleClick();
    HandleSingleClick();
    UpdatePressTimer();
    StartLongPress();
    UpdateBrightness();
    ApplyLedOutput();

    previousButtonState = currentButtonState;

    CyDelay(LOOP_DELAY_MS);
}


static void HandleButtonRelease(void)
{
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
}


static void UpdateClickTimer(void)
{
    if(clickCount == 1u)
    {
        clickTimerMs += LOOP_DELAY_MS;
    }
}


static void HandleDoubleClick(void)
{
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
}


static void HandleSingleClick(void)
{
    if((clickCount == 1u) &&
       (clickTimerMs >= CLICK_TIMEOUT_MS))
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
}


static void UpdatePressTimer(void)
{
    if(currentButtonState == 0u)
    {
        pressTimerMs += LOOP_DELAY_MS;
    }
    else
    {
        pressTimerMs = 0u;
    }
}


static void StartLongPress(void)
{
    if((pressTimerMs >= LONG_PRESS_TIMEOUT_MS) &&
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
}


static void UpdateBrightness(void)
{
    if((longPressActive == 1u) &&
       (currentButtonState == 0u))
    {
        if(brightnessIncreasing == 1u)
        {
            if(brightness < MAX_BRIGHTNESS)
            {
                brightness += BRIGHTNESS_STEP;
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
            if(brightness > MIN_BRIGHTNESS)
            {
                brightness -= BRIGHTNESS_STEP;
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
}


static void ApplyLedOutput(void)
{
    if(lampState == 0u)
    {
        PWM_LED_WriteCompare(0u);
    }
    else if(ecoMode == 1u)
    {
        PWM_LED_WriteCompare(ECO_BRIGHTNESS);
    }
    else
    {
        PWM_LED_WriteCompare(brightness);
    }
}
/* [] END OF FILE */
