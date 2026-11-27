[![MCHP](images/microchip.png)](https://www.microchip.com)

## Dartboard Spinning Game With Stepper Motor

<br>This repository features a stepper motor control application designed for a spinning dartboard, which includes an implementation based on the AVR16EB32 device. Check the [*Release Notes*](#release-notes) section to see the available functionality of the current release.

<br>The aim of this application is to increase the difficulty of a regular Darts game, by spinning the dartboard with a stepper motor, with different speeds and rotation directions, each time a push button is pressed. The stepper motor can spin the board, but it needs some feedback from a sensor to align the board to the starting position when the game is started. A Hall sensor and a magnet attached to the back of the board are used to detect the initial position and align the board.

<br><b>AVR EB</b> has two new peripherals: the Timer Counter type E (TCE) and the Waveform Extension (WEX), with new hardware capabilities designed to handle functions typically managed by software in motor control, as described in the [Getting Started with the TCE and WEX](https://onlinedocs.microchip.com/oxy/GUID-8FB8D192-E8C9-4748-B991-D4D842E01591-en-US-1/index.html) and in the [AVR® EB Data Sheet](https://www.microchip.com/en-us/product/avr16eb32#document-table)

<h2> Table of Contents </h2>

- [Dartboard Spinning Game With Stepper Motor](#dartboard-spinning-game-with-stepper-motor)
- [Release Notes](#release-notes)
- [Related Documentation](#related-documentation)
- [Software Used](#software-used)
- [Hardware Used](#hardware-used)
- [Solution Diagram](#solution-diagram)
- [Quick Start Guide](#quick-start-guide)
  - [Physical Setup](#physical-setup)
  - [Pin Mapping Legend](#pin-mapping-legend)
  - [Configuration Settings](#configuration-settings)
- [Programming the AVR® MCU](#programming-the-avr-mcu)
  - [Programming Using MPLAB® X IDE](#programming-using-mplab-x-ide)
  - [Programming Using VS Code®](#programming-using-vs-code)
- [Software Description](#software-description)
  - [Application Block Overview](#application-block-overview)
  - [Application Flowchart](#application-flowchart)
  - [Application Programming Interface Functions](#application-programming-interface-functions)
  - [Configurable Parameters](#configurable-parameters)
  - [Application Interrupt Window Time](#application-interrupt-window-time)
  - [Motor Drive Sequence](#motor-drive-sequence)
  - [Alignment Using a Hall Sensor](#alignment-using-a-hall-sensor)
- [Results](#results)
- [Summary](#summary)

## Release Notes

Version 1.0.0 features:

- Support for stepper motors
- Starting position detection and alignment
- Voltage Bus analog measurement at run time
- Support for Full-Step, Half-Step and Micro-step (0.05625 electrical degrees per step) modes
- PWM switching frequency at 20 kHz

## Related Documentation

More details and code examples on the AVR16EB32 can be found at the following links:

- [AVR<sup>®</sup> EB Product Page](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/8-bit-mcus/avr-mcus/avr-eb?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- [AVR<sup>®</sup> EB Code Examples](https://github.com/microchip-pic-avr-examples?q=AVR16EB32)
- [AVR EB Stepper Example Code on GitHub](https://github.com/microchip-pic-avr-examples/avr16eb32-stepper-drive-mplab-mcc)
- [Stepper Driver Reference Design](https://www.microchip.com/en-us/tools-resources/reference-designs/smart-stepper-motor-driver)

## Software Used

- [MPLAB® X IDE v6.35 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- [MPLAB Code Configurator (MCC) v5.9.0 or newer](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- [MPLAB® Tools for VS Code® v1.2.5 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- [MPLAB® XC8 compiler v4.00 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- [AVR-Ex DFP v2.12.239 or newer](https://packs.download.microchip.com/)

## Hardware Used

- [AVR<sup>®</sup> EB](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/8-bit-mcus/avr-mcus/avr-eb?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-darts-game-github&utm_bu=MCU08)
- Stepper driver board (design files can be requested [here](https://www.microchip.com/en-us/tools-resources/reference-designs/smart-stepper-motor-driver)). This PCB is designed to mount to the back of a NEMA 17 motor (42 mm x 42 mm)
- Bipolar stepper motor (such as 42BYGHW609)
- A digital Hall sensor module (such as Hall A44E)
- A voltage power supply (12-24V nominal and 1-3A current capability, depending on the chosen motor)
- Pickit 5

## Solution Diagram

<br><img src="images/solution_diagram.png">

## Quick Start Guide

### Physical Setup

The AVR16EB32 is used along with the stepper driver board, the stepper motor, a Hall sensor for position initial alignment and a voltage power supply.

<br>Connection steps:

1. Connect the motor phase wires to the connector from the stepper driver board.
2. Connect the Hall sensor wires to the stepper driver board.
3. Connect the voltage power supply wires to the conector from the stepper driver board and power it.
4. Connect the Pickit 5 to the designated connector of the stepper driver board and via an USB cable to a laptop/PC.
5. Program the AVR16EB32 present on the stepper driver board.
6. Disconnect the Pickit 5.

<h4> Example Setup: </h4>

<br><img src="images/full_setup.png">

### Pin Mapping Legend

<h4> Pin Mapping Legend From AVR16EB32 to the Stepper Driver Board</h4>

| Pin Name                        | AVR16EB32 Pin         | Stepper Driver Pin    |
|:-------------------------------:|:---------------------:|:---------------------:|
|Drive A High                     |PD0                    | P1H                   |
|Drive A Low                      |PD1                    | P1L                   |
|Drive B High                     |PD2                    | P2H                   |
|Drive B Low                      |PD3                    | P2L                   |
|Drive C High                     |PD4                    | P3H                   |
|Drive C Low                      |PD5                    | P3L                   |
|Drive D High                     |PD6                    | P4H                   |
|Drive D Low                      |PD7                    | P4L                   |
|Push Button                      |PF3                    | AN1                   |
|Hall Sensor                      |PF1                    | DIR                   |
|V<sub>BUS</sub>                  |PF2                    | SENSE                 |

### Configuration Settings

<br>The following configuration settings (apart from the default values) are needed to run the demo with the 42BYGHW609 motor.
<br>Edit the settings in the [`stepper.h`](#configurable-parameters) configuration file according to the usage scenario.

<br><h3> Stepper Settings </h3>

```c
/* USER DEFINE CONFIGS*/
/* MOTOR SPECIFIC*/
#define R                  2.4              /* Motor Windings Resistance  [ohm] */
#define I_OUT              50              /* Motor Output Current Limit [mA] */
#define STEP_SIZE          1.8              /* Motor degrees / full-step */
#define KV                 5.6              /* Proportionality constant for BEMF compensation 1.0 ... 10.0 */
#define RELEASE_IN_IDLE    true             /* True: for power savings, the current through the coils is stopped. */

/* Select the desired stepping mode(only one of them) */
//#define STEPPING_MODE FULL_STEP
//#define STEPPING_MODE HALF_STEP
#define STEPPING_MODE MICRO_STEP

/* BOARD SPECIFIC*/
#define K_VBUS          5.0                 /* Board voltage divider ratio */
#define ADC_VREF        5.00                /* ADC Voltage Reference */
```

## Programming the AVR® MCU

This code example supports both MPLAB X IDE and Visual Studio® Code (VS Code) for programming the hardware. The processes to program the boards using the two tools is explained below.

### Programming Using MPLAB® X IDE

This chapter demonstrates how to use the MPLAB X IDE to program an AVR device with an `Example_Project.X`. This is applicable to other projects.

1. Connect the board to the PC.

2. Open the `Example_Project.X` project in MPLAB® X IDE.

3. Right click the project and select Set as Main Project.
  <br>
  <br><img src="images/set_main_project.png">

4. Select the desired configuration.
  <br>
  <br><img src="images/select_config.png">

5. Clean and build the `Example Project.X` project by clicking **Clean and Build Project**.
  <br>
  <br><img src="images/clean_build_compile.png">

6. Click **Make and Program Device** to program the project to the board.
  <br>
  <br><img src="images/program_project.png">

### Programming Using VS Code®

This chapter demonstrates how to use the VS Code to program an AVR device with an `Example_Project.X`. This is applicable to other projects.

1.  Connect the board to the PC.

2.  Open the `Example_Project.X` project in VS Code.

3.  Clean and build the project.
    <br>Press `Ctrl` + `Shift` + `P` on the keyboard and select MPLAB CMake: Clean and Build.
    <br>
    <br><img src="images/Program_Clean_and_Build.png" width="800">

4.  Select the desired configuration.
    <br>
    <br><img src="images/Program_Select_Config.png" width="800">

5.  Program the project to the board.
    <br>Press `Ctrl` + `Shift` + `P` on the keyboard and select MPLAB: Program device.
    <br>
    <br><img src="images/Program_Make_and_Program_Device.png" width="800">

6.  Select the desired configuration.
    <br>
    <br><img src="images/Program_Select_Config.png" width="800">

7.  Select AVRxxxxx Curiosity Nano in the Connected Hardware Tool section of the project settings:
    <br>
    <br><img src="images/Program_Tool_Selection.png" width="800">
    <br>

<b>Important!</b>
<br>When trying to program the board, a pop-up window might show up saying the build for that project is not found. If the window appears, click the **Debug Anyway** button.

## Software Description

### Application Block Overview

<br><img src="images/application_block_overview.png">

### Application Flowchart

<br><img src="images/application_flowchart.png">

1. Short press the SW2 button on the stepper driver board. The motor starts spinning 300 steps in clockwise (CW) direction, then 300 steps in counter clockwise (CCW) direction, and then repeat. The speed is set to 180 electrical degrees per second, meaning 30 electrical rotations per minute (eRPM).
2. Short press again the SW2 button on the stepper driver board. The motor starts spinning 600 steps in CW direction, then 300 steps in CCW direction, and then repeat. The speed is set to 360 electrical degrees per second, meaning 60 eRPM.
3. Short press again the SW2 button on the stepper driver board. The motor starts spinning 100 steps in CW direction, then 100 steps in CCW direction, and then repeat. The speed is set to 720 electrical degrees per second, meaning 120 eRPM.
4. Short press again the SW2 button on the stepper driver board. The motor continues to spin until a transition from the Hall sensor is detected, then the motor stops and enters Idle mode. If the Hall sensor is not connected, the motor can be stopped at any time by short pressing the SW2 button again.
5. Short press the SW2 button one more time to repeat the whole process, restarting from step 1.

### Application Programming Interface Functions

<br> The public APIs, that can be used by the user, in `stepper.h` are the following:

<br>• <b>`Stepper_Init()`</b> - Initialization function, needs to be called before any other function
<br>• <b>`Stepper_TimeTick()`</b> - Called periodically from an interrupt context, represents the motor time base
<br>• <b>`Stepper_Move()`</b> - Spins the motor in open-loop with a number of steps, a chosen acceleration or deceleration and based on the speed limit and the voltage bus parameter
<br>• <b>`Stepper_GetVbus()`</b> - Returns the voltage value expressed in millivolts

<b>Important:</b> Use only the public APIs from the `stepper.h` file so as not to alter the library functionality in any way.

### Configurable Parameters

<br>• <b>`R`</b> - Motor resistance measured phase-to-phase, expressed in ohms
<br>• <b>`I_OUT`</b> - Motor output current limit, expressed in milliamperes
<br>• <b>`STEP_SIZE`</b> - Motor number of electrical degrees per full-step
<br>• <b>`KV`</b> - Constant used for Back-Electromotive Force (BEMF) compensation, provided by the data sheet of the motor
<br>• <b>`STEP_SIZE`</b> - Enables or disables the current flow through the motor coils when there is no movement, used for power savings
<br>• <b>`STEPPING_MODE`</b> - Used to switch from full-step, half-step or micro-step modes
<br>• <b>`ADC_VREF`</b> - The voltage reference (this application has a 5V logic)
<br>• <b>`K_VBUS`</b> - The voltage divider, used to scale the V<sub>BUS</sub> to be able to measure it with the `ADC_VREF` logic, dependent on the power board

<br> If the initial values are maintained, the motor will operate but performance may not be optimal. However, these settings above provide a good starting point for further tuning to meet the requirements of a custom application.

### Application Interrupt Window Time

<br><img src="images/interrupt_window_time.png">

Interrupt Service Routines (ISRs) used by the application:

1. Stepper timer interrupt - 50-μs period (handles motor time base, updates a time flag)
2. Button timer interrupt - 1-ms period (handles button status)

### Motor Drive Sequence

<h4> Micro-step Mode </h4>

<br> To obtain a smoother movement and better positioning, the driving waveform is an approximation of a sinewave.
In the current implementation, the 1.8 degrees precision of the full-step is divided into 32 micro-steps, resulting in a micro-stepping precision of 0.05625 electrical degrees per step.

<br> Ideal waveforms of the current that flows through the coils:

<br><img src="images/microstep.png">

For more details check [AVR EB Stepper Example Code on GitHub](https://github.com/microchip-pic-avr-examples/avr16eb32-stepper-drive-mplab-mcc).

### Alignment Using a Hall Sensor

<br> The alignment of the dartboard to the initial position mode is done by monitoring the digital Hall sensor signal. The motor spins the dartboard until the Hall sensor has a transition (from `1` logic to `0` logic) when the rotor magnet passes by.

<br><img src="images/reading_hall_sensor.png">

## Results

The image below presents a capture of the 42BYGHW609 stepper motor, in Microstep mode.<br>
Oscilloscope traces:

* (Blue Trace) Phase Voltage for one end of coil A - Referenced to ground
* (Yellow Trace) Phase Voltage for the other end of coil A - Referenced to ground
* (Green Trace) Phase Current through coil A - Current probe direction from the motor towards the board

|      Mode           |Supply Voltage [V]| Current Consumption RMS [A] | e-RPM    |
|:-------------------:|:----------------:|:---------------------------:|:--------:|
|     **PWM**         |     24           |     1.41                    |   300    |

<br><img src="images/microstep_capture.png">

The assembled demo can be seen below.
<br><img src="images/ResultDemo.png">
## Summary

<br>This project provides support for spinning a stepper motor using the Micro-Step mode in an Open-Loop configuration and feedback from a Hall sensor to align the motor to a predefined starting position. The control algorithm is straightforward and robust and it can be implemented on a variety of low-end MCUs that have a few timer capabilities, with eight available PWM output channels and an ADC.
The spinning adds a new challenge to the classic darts game, whith the aim of increasing the skills of the player.
