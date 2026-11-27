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

#ifndef STEPPER_H
#define STEPPER_H


#include <stdint.h>
#include <avr/io.h>


/* Total number of steps a motor spins in a duration */
typedef int32_t  								stepper_position_t;

/* Set ADC input */
#define VBUS_ADC           						ADC_MUXPOS_AIN18_gc

/* USER DEFINE CONFIGS*/
/* MOTOR SPECIFIC*/
#define R                  2.4                  /* Motor Windings Resistance  [ohm] */
#define I_OUT              10                   /* Motor Output Current Limit [mA] */
#define STEP_SIZE          1.8                  /* Motor degrees / full-step */
#define KV                 5.6                  /* Proportionality constant for BEMF compensation 1.0 ... 10.0 */
#define RELEASE_IN_IDLE    1U                   /* True: for power savings, the current through the coils is stopped. */


/* Select the desired stepping mode(only one of them) */
//#define STEPPING_MODE FULL_STEP
//#define STEPPING_MODE HALF_STEP
#define STEPPING_MODE MICRO_STEP


/* BOARD SPECIFIC*/
#define K_VBUS          5.0                     /* Board voltage divider ratio */
#define ADC_VREF        5.00                    /* ADC Voltage Reference */


/* Definitions for stepper drive modes */
#define HALF_STEP   							1
#define FULL_STEP   							2
#define MICRO_STEP  							3


#if STEPPING_MODE == 							FULL_STEP
#define K_MODE         							1
#define STRING         							"Full-Step"
#endif 

#if STEPPING_MODE == 							HALF_STEP
#define K_MODE         							2
#define STRING         							"Half-Step"
#endif 

#if STEPPING_MODE == 							MICRO_STEP
#define K_MODE         							32.0
#define STRING         							"Microstep"
#endif 


/*PWM Interrupt Interval */
#define TICK_INTERVAL   50.0                    /* Microseconds */


/* DEGPS - degrees per second */
/* Converts degrees per second into 16 bit integer */
#define DEGPS_TO_U16(dps)                       ({uint16_t retval; float tmp = ((float)(dps) * 65536.0 * TICK_INTERVAL * K_MODE) / (STEP_SIZE * 1000000.0) + 0.5; retval = (uint16_t)tmp; retval;})

/* Converts 16 bit integer into degrees per second */
#define U16_TO_DEGPS(u16)                       (float)((STEP_SIZE * (float)(u16) * 1000000.0) / (65536.0 * TICK_INTERVAL * K_MODE))

/* Speed limit */
#define  SPEED_LIMIT(SPEED_U16)                 (uint16_t)(((SPEED_U16) > 32768U) ? (32768U) : (SPEED_U16))

/* Converts steps into substeps */
#define STEPS_TO_SUBSTEPS(STEPS)                ({stepper_position_t retval; float tmp = (float)(STEPS)*(float)K_MODE; retval = (stepper_position_t)tmp; retval;})                                            
#define SUBSTEPS_TO_STEPS(SUBST)                ((float)(SUBST)/(float)K_MODE)


/* Function Prototypes*/
/* params:
    steps: if negative, then go CCW, if positive - go CW
    acceleration, deceleration: steps / s^2
    speed: steps/s
    vbus: vbus expressed in mV

  returns: new position of the stepper motor
*/
stepper_position_t 								Stepper_Move(stepper_position_t initial_position, stepper_position_t steps, uint16_t acceleration, uint16_t deceleration, uint16_t speed_limit, uint16_t vbus_mv);
void               								Stepper_TimeTick(void);  /* Called periodically from interrupt context */
void               								Stepper_Init(void);
uint16_t           								Stepper_GetVBus(adc_channel_t channel);  /*  Function that returns the voltage expressed in mV */

#endif /*  STEPPER_H  */