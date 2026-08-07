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
#include "lamp_controller.h"


int main(void)
{
    CyGlobalIntEnable;

    Logger_Start();

    LogMessage(
        LOG_LEVEL_INFO,
        "System started"
    );

    LampController_Init();

    for(;;)
    {
        LampController_Update();
    }
}

/* [] END OF FILE */