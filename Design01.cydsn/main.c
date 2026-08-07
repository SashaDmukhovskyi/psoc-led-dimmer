/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * ========================================
*/

#include "project.h"

#define LOG_LEVEL LOG_LEVEL_INFO
#include "logger.h"

#include "lamp_controller.h"


int main(void)
{
    CyGlobalIntEnable;

    Logger_Start();

    LOG_INFO(
        "SYSTEM",
        "System started"
    );

    LampController_Init();

    for(;;)
    {
        LampController_Update();
    }
}

/* [] END OF FILE */