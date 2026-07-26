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
#include "project.h"

int main(void)
{
    uint8 lampState = 0u;
    uint8 currentButtonState = 1u;
    uint8 previousButtonState = 1u;
    CyGlobalIntEnable; /* Enable global interrupts. */

    /* Place your initialization/startup code here (e.g. MyInst_Start()) */
    PWM_LED_Start();

    for(;;)
    {
        /* Place your application code here. */
        currentButtonState = Button_Read();
        
        if((currentButtonState == 0) && (previousButtonState == 1))
        {
            lampState = !lampState;
        }
        
        if(lampState == 1u)
        {
            PWM_LED_WriteCompare(500);
        }
        else
        {
            PWM_LED_WriteCompare(0);
        }
        
        previousButtonState = currentButtonState;
    }
}

/* [] END OF FILE */
