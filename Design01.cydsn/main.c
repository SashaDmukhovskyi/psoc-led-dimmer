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
    uint8 ecoMode = 0u;
    uint8 clickCount = 0u;
    uint16 clickTimerMs = 0u;
    uint16 pressTimerMs =0u;
    uint8 longPressActive = 0u;
    uint16 brightness = 500u;
    uint8 brightnessIncreasing = 1u;
    
    CyGlobalIntEnable; /* Enable global interrupts. */

    /* Place your initialization/startup code here (e.g. MyInst_Start()) */
    PWM_LED_Start();

    for(;;)
    {
        /* Place your application code here. */
        currentButtonState = Button_Read();
        
        if((currentButtonState == 1u) && (previousButtonState == 0u))
        {
            if(longPressActive == 1u)
            {
                longPressActive = 0u;
                clickCount = 0u;
                clickTimerMs = 0u;
            }
            else
            {
                clickCount ++;
            }
        }
        
        
        if(clickCount == 1u)
        {
            clickTimerMs += 10u;
        }
        
        
        if(clickCount == 2u)
        {
            lampState = 1u;
            ecoMode = !ecoMode;
            clickCount = 0u;
            clickTimerMs = 0u;
        }
        
        if((clickCount == 1u) && (clickTimerMs >= 300u))
        {
            lampState = !lampState;
            ecoMode = 0u;
            clickCount = 0u;
            clickTimerMs = 0u;
        }
        
        
        if(currentButtonState == 0u)
        {
            pressTimerMs += 10u;
        }
        else
        {
            pressTimerMs = 0u;
        }
        
        if(pressTimerMs >= 1000u)
        {
            longPressActive = 1u;
            lampState = 1u;
            ecoMode = 0u;
        }
        
        
        if((longPressActive == 1u) && (currentButtonState == 0u))
        {
            if(brightnessIncreasing == 1u)
            {
                if(brightness < 995u)
                {
                    brightness += 5;
                }
                else
                {
                    brightnessIncreasing = 0u;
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
                }
            }
        }
            
        
        
        
        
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

