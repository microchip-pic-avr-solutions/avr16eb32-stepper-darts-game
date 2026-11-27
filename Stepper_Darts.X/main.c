 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
 [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include <stdio.h>
#include "mcc_generated_files/system/system.h"
#include "util/delay.h"
#include "stepper.h"
#include "button.h"

#define SPINS_PER_SECOND_M1        (180U)    //180 / 360 degrees = 0.5 spins per second 
#define SPINS_PER_SECOND_M2        (360U)    //360 / 360 degrees = 1 spins per second 
#define SPINS_PER_SECOND_M3        (720U)    //720 / 360 degrees = 2 spins per second  
#define SPINS_PER_SECOND_M4        (720U)    //720 / 360 degrees = 2 spins per second 
#define DRIVE_LENGTH_M1            (300U)    //Number of steps in mode 1
#define DRIVE_LENGTH_M2            (600U)    //Number of steps in mode 2
#define DRIVE_LENGTH_M3            (100U)    //Number of steps in mode 3
#define DRIVE_LENGTH_M4            (40U)     //Number of steps in mode 4

typedef enum
{
    STATE_MODE0 ,
    STATE_MODE1 ,
    STATE_MODE2 ,
    STATE_MODE3 , 
    STATE_MODE4 ,
    STATE_MAX_MODES     // Acts as a total count 
} appState_t;


static stepper_position_t stepper_position = 0;
static stepper_position_t sub_steps;
uint16_t speed;
static appState_t appState;
volatile button_state_t userButton2Status;

//User functions
static void UserButtonsGetStatus(void);
static void DartsMode(void);
static void StateUpdate(void);
static void CW_CCW_Play(uint16_t spd, uint16_t stps);

// Function to start the spepper dependent on VBUS
stepper_position_t Stepper_Start(stepper_position_t position, stepper_position_t displacement, uint16_t speed);

int main(void)
{   
    //System initialize 
    SYSTEM_Initialize();
    //Callback registers
    TCE0_OverflowCallbackRegister(&Stepper_TimeTick);
    RTC_SetOVFIsrCallback(&UserButtonsGetStatus);
    
    //Stepper initialize
    Stepper_Init();
    
    //Set starting state
    appState = STATE_MODE0;
    
    // main loop
    while(1)
    {
        //Check if button is pressed and update state
        StateUpdate();

        //Go through the selected mode
        DartsMode();                
    }
}

//Poling function that verify the Button status - can check multiple buttons at once
static void UserButtonsGetStatus(void)
{
    userButton2Status = Button2GetStatus();  
}

//Check the button status, if there is a Short Press event on Button 2 then increment the Application state machine
static void StateUpdate(void)
{
    if(userButton2Status == BUTTON_SHORT_PRESS)
        {
            while(userButton2Status != BUTTON_IDLE)
            {
                userButton2Status = BUTTON_IDLE;
            }
            uint8_t nextState = ((uint8_t)appState + 1U) % (uint8_t)STATE_MAX_MODES;
            appState = (appState_t)nextState;
        }
}

//Darts game state machine implementation
static void DartsMode(void)
{
    switch(appState)
        {  
            case STATE_MODE0:
            {
                // Do nothing and leave stepper motor in idle mode
                break;
            }
            
            case STATE_MODE1:
            {
                // Start mode 1 - spin the stepper at a set speed in both directions
                CW_CCW_Play(SPINS_PER_SECOND_M1, DRIVE_LENGTH_M1);
                break;
            }
            
            case STATE_MODE2:
            {
                // Start mode 2 - spin the stepper at a set speed in both directions
                CW_CCW_Play(SPINS_PER_SECOND_M2, DRIVE_LENGTH_M2);
                break;
            }
            
            case STATE_MODE3:
            {
                // Start mode 3 - spin the stepper at a set speed in both directions
                CW_CCW_Play(SPINS_PER_SECOND_M3, DRIVE_LENGTH_M3);
                break;
            }
            
            case STATE_MODE4:
            {
                //Start mode 4 - Spin the stepper in bursts until Hall sensor is reached - alignment to default Darts board state
                sub_steps = STEPS_TO_SUBSTEPS(DRIVE_LENGTH_M4);
                speed = SPEED_LIMIT(DEGPS_TO_U16(SPINS_PER_SECOND_M4));
                
                //Keep stepping until the board magnet is aligned to the Hall sensor 
                while ((bool)HALL_GetValue())
                {
                    //small stepping bursts
                    stepper_position = Stepper_Start(stepper_position, sub_steps, speed);
                    
                    //Failsafe to stop the spinning with a button Short Press in case the Hall is not connected or defect
                    if(userButton2Status == BUTTON_SHORT_PRESS)
                    {
                        while(userButton2Status != BUTTON_IDLE)
                        {
                            userButton2Status = BUTTON_IDLE;
                        }
                        appState = STATE_MODE0;
                        break;
                    }
                }
                
                //Once the Darts board is aligned, move the state to Idle state 0
                appState = STATE_MODE0;
                break;
            }
                    
            default: /*do nothing */ break;                
        } 
}

//Function to spin the stepper for a defined number of steps in both directions
static void CW_CCW_Play(uint16_t spd, uint16_t stps)
{
    sub_steps = STEPS_TO_SUBSTEPS((float)stps);
    speed = SPEED_LIMIT(DEGPS_TO_U16((float)spd));
    //CW steps
    stepper_position = Stepper_Start(stepper_position, sub_steps, speed);

    sub_steps = -STEPS_TO_SUBSTEPS((float)stps);
    //CCW steps
    stepper_position = Stepper_Start(stepper_position, sub_steps, speed);
}

//Function to spin the stepper with a fixed acceleration and deceleration and measuring VBUS. return current position after stop
stepper_position_t Stepper_Start(stepper_position_t position, stepper_position_t displacement, uint16_t speed)
{
    uint16_t acc   = DEGPS_TO_U16(0.3);
    uint16_t decc  = DEGPS_TO_U16(0.3);
    uint16_t vbus;

    vbus = Stepper_GetVBus(VBUS_ADC);
    stepper_position_t start_position = Stepper_Move(position, displacement, acc, decc, speed, vbus);
    return start_position;
}