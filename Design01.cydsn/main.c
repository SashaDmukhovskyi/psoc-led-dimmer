/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "project.h"

/* Enable informational, warning and error logs in this module */
#define LOG_LEVEL LOG_LEVEL_INFO
#include "logger.h"

#include "lamp_controller.h"


/**
 * @brief Application entry point.
 *
 * Initializes the logger and lamp controller, then continuously
 * processes button input and updates the LED.
 *
 * @return This function does not return because it contains an infinite loop.
 */
int main(void)
{
    /* Enable interrupt processing for the entire application */
    CyGlobalIntEnable;

    /* Initialize the UART logger */
    Logger_Start();

    /* Record successful application startup */
    LOG_INFO(
        "SYSTEM",
        "System started"
    );

    /* Initialize the lamp controller and restore the saved brightness */
    LampController_Init();

    /* Run the application continuously */
    for(;;)
    {
        /* Process button events, lamp modes and LED brightness */
        LampController_Update();
    }
}

/* [] END OF FILE */