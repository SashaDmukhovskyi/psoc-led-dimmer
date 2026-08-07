/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

/* Enable debug messages and all higher-priority log levels */
#define LOG_LEVEL 4u

#include "lamp_controller.h"
#include "brightness_storage.h"
#include "logger.h"

/* Delay between controller updates, in milliseconds */
#define LOOP_DELAY_MS          10u

/* Maximum waiting time for the second click */
#define CLICK_TIMEOUT_MS       300u

/* Time required to recognize a long press */
#define LONG_PRESS_TIMEOUT_MS  1000u

/* Fixed PWM compare value used in Eco mode */
#define ECO_BRIGHTNESS         100u

/* Brightness used when no valid value is stored in EEPROM */
#define DEFAULT_BRIGHTNESS     500u

/* Lowest allowed normal brightness value */
#define MIN_BRIGHTNESS         10u

/* Highest allowed normal brightness value */
#define MAX_BRIGHTNESS         995u

/* Brightness change applied during each controller update */
#define BRIGHTNESS_STEP        5u


/* Current lamp state: 0 means OFF, 1 means ON */
static uint8 lampState;

/* Current active-low button state: 0 means pressed, 1 means released */
static uint8 currentButtonState;

/* Button state recorded during the previous controller update */
static uint8 previousButtonState;

/* Current operating mode: 0 means normal mode, 1 means Eco mode */
static uint8 ecoMode;

/* Number of short clicks detected within the click timeout */
static uint8 clickCount;

/* Time elapsed since the first short click */
static uint16 clickTimerMs;

/* Time for which the button has continuously remained pressed */
static uint16 pressTimerMs;

/* Indicates whether the current button press was recognized as long */
static uint8 longPressActive;

/* Current PWM compare value used for normal LED brightness */
static uint16 brightness;

/* Brightness adjustment direction: 1 means increasing, 0 means decreasing */
static uint8 brightnessIncreasing;


/* Internal button and LED processing functions */
static void HandleButtonRelease(void);
static void UpdateClickTimer(void);
static void HandleDoubleClick(void);
static void HandleSingleClick(void);
static void UpdatePressTimer(void);
static void StartLongPress(void);
static void UpdateBrightness(void);
static void ApplyLedOutput(void);


/**
 * @brief Initializes the lamp controller.
 *
 * Resets the controller state, starts PWM, restores the saved
 * brightness and applies the initial LED output.
 */
void LampController_Init(void)
{
    /* Set the initial controller state */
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

    /* Start the PWM component controlling the LED */
    PWM_LED_Start();

    /* Replace the default brightness with the saved value when available */
    BrightnessStorage_Init(&brightness);

    /* Apply the initial lamp state and brightness */
    ApplyLedOutput();

    LOG_INFO(
        "LAMP",
        "Lamp controller initialized"
    );
}


/**
 * @brief Performs one lamp controller update.
 *
 * Reads the button, detects click events, adjusts brightness
 * and applies the resulting PWM output.
 */
void LampController_Update(void)
{
    /* Read the current active-low button state */
    currentButtonState = Button_Read();

    /* Process button events and update the controller state */
    HandleButtonRelease();
    UpdateClickTimer();
    HandleDoubleClick();
    HandleSingleClick();
    UpdatePressTimer();
    StartLongPress();
    UpdateBrightness();
    ApplyLedOutput();

    /* Store the current state for edge detection during the next update */
    previousButtonState = currentButtonState;

    /* Maintain the fixed controller update interval */
    CyDelay(LOOP_DELAY_MS);

    /* Advance the uptime value included in log messages */
    Logger_Tick(LOOP_DELAY_MS);
}


/**
 * @brief Processes the transition from a pressed to a released button.
 *
 * A short press increases the click counter. Releasing the button
 * after a long press saves the selected brightness.
 */
static void HandleButtonRelease(void)
{
    /* Detect the active-low button release edge: 0 to 1 */
    if((currentButtonState == 1u) &&
       (previousButtonState == 0u))
    {
        if(longPressActive == 1u)
        {
            /* Save the brightness selected during the long press */
            BrightnessStorage_Save(brightness);

            LOG_DEBUG(
                "BUTTON",
                "Long press finished"
            );

            /* Prevent the long press from being processed as a short click */
            longPressActive = 0u;
            clickCount = 0u;
            clickTimerMs = 0u;
        }
        else
        {
            /* Register a completed short click */
            clickCount++;

            LOG_DEBUG(
                "BUTTON",
                "Short click detected"
            );
        }
    }
}


/**
 * @brief Updates the time available for detecting a double click.
 */
static void UpdateClickTimer(void)
{
    /* Start counting after the first short click */
    if(clickCount == 1u)
    {
        clickTimerMs += LOOP_DELAY_MS;
    }
}


/**
 * @brief Processes a detected double click.
 *
 * Turns the lamp on and switches between normal and Eco modes.
 */
static void HandleDoubleClick(void)
{
    if(clickCount == 2u)
    {
        /* A double click always leaves the lamp switched on */
        lampState = 1u;

        /* Toggle between normal and Eco modes */
        ecoMode = !ecoMode;

        if(ecoMode == 1u)
        {
            LOG_INFO(
                "MODE",
                "Eco mode enabled"
            );
        }
        else
        {
            LOG_INFO(
                "MODE",
                "Eco mode disabled"
            );

            LOG_DEBUG(
                "LED",
                "Normal brightness: %u",
                (unsigned int)brightness
            );
        }

        /* Reset the double-click detection state */
        clickCount = 0u;
        clickTimerMs = 0u;
    }
}


/**
 * @brief Processes a detected single click.
 *
 * A single click is confirmed when the second click does not arrive
 * before the click timeout expires.
 */
static void HandleSingleClick(void)
{
    if((clickCount == 1u) &&
       (clickTimerMs >= CLICK_TIMEOUT_MS))
    {
        /* Toggle the lamp and return to normal mode */
        lampState = !lampState;
        ecoMode = 0u;

        if(lampState == 1u)
        {
            LOG_INFO(
                "LED",
                "Lamp ON"
            );

            LOG_DEBUG(
                "LED",
                "Current brightness: %u",
                (unsigned int)brightness
            );
        }
        else
        {
            LOG_INFO(
                "LED",
                "Lamp OFF"
            );
        }

        /* Prepare the click detector for the next interaction */
        clickCount = 0u;
        clickTimerMs = 0u;
    }
}


/**
 * @brief Measures how long the button remains pressed.
 */
static void UpdatePressTimer(void)
{
    if(currentButtonState == 0u)
    {
        /* Increase the press duration while the button is held */
        pressTimerMs += LOOP_DELAY_MS;
    }
    else
    {
        /* Reset the duration after the button is released */
        pressTimerMs = 0u;
    }
}


/**
 * @brief Activates brightness adjustment after a long press.
 */
static void StartLongPress(void)
{
    if((pressTimerMs >= LONG_PRESS_TIMEOUT_MS) &&
       (longPressActive == 0u))
    {
        /* Mark the long press as active only once */
        longPressActive = 1u;

        /* Brightness adjustment requires the lamp in normal mode */
        lampState = 1u;
        ecoMode = 0u;

        LOG_DEBUG(
            "BUTTON",
            "Long press started"
        );
    }
}


/**
 * @brief Adjusts brightness while the button remains pressed.
 *
 * Brightness moves between its minimum and maximum values.
 * The direction changes whenever one of the limits is reached.
 */
static void UpdateBrightness(void)
{
    if((longPressActive == 1u) &&
       (currentButtonState == 0u))
    {
        if(brightnessIncreasing == 1u)
        {
            if(brightness < MAX_BRIGHTNESS)
            {
                /* Increase brightness by one adjustment step */
                brightness += BRIGHTNESS_STEP;
            }
            else
            {
                /* Begin decreasing after reaching the upper limit */
                brightnessIncreasing = 0u;

                LOG_DEBUG(
                    "LED",
                    "Maximum brightness reached"
                );
            }
        }
        else
        {
            if(brightness > MIN_BRIGHTNESS)
            {
                /* Decrease brightness by one adjustment step */
                brightness -= BRIGHTNESS_STEP;
            }
            else
            {
                /* Begin increasing after reaching the lower limit */
                brightnessIncreasing = 1u;

                LOG_DEBUG(
                    "LED",
                    "Minimum brightness reached"
                );
            }
        }
    }
}


/**
 * @brief Writes the required compare value to the PWM component.
 *
 * The output depends on the lamp state and selected operating mode.
 */
static void ApplyLedOutput(void)
{
    if(lampState == 0u)
    {
        /* Disable the LED output */
        PWM_LED_WriteCompare(0u);
    }
    else if(ecoMode == 1u)
    {
        /* Use the fixed low brightness assigned to Eco mode */
        PWM_LED_WriteCompare(ECO_BRIGHTNESS);
    }
    else
    {
        /* Use the adjustable brightness value in normal mode */
        PWM_LED_WriteCompare(brightness);
    }
}

/* [] END OF FILE */