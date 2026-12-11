# Adaptive Street Light Control System Using Time and Environmental Illumination

## 1.Project Overview

The Adaptive Street Light Control System is an embedded systems project developed using the LPC2148 ARM7 microcontroller.The system automatically controls street light operation based on predefined time settings and surrounding environmental light intensity.An LDR sensor is used to detect ambient light intensity through the ADC. The RTC maintains date and time information. The microcontroller processes these inputs and controls the street light accordingly.A 16x2 LCD displays the system information, while a 4x4 keypad allows the user to navigate the menu and configure RTC settings.

## 2.Objective

To control street lights automatically based on predefined time schedules and surrounding light conditions, helping to reduce unnecessary power consumption.

## 3.Hardware Requirements

LPC2148 ARM7 Microcontroller

LDR Sensor Module

16x2 LCD Display

4x4 Matrix Keypad

LED Street Light Indicator

RTC

External Interrupt

Connecting Wires

Power Supply

## 4.Software Requirement

Embedded C

Keil µVision IDE

Proteus Design Suite

ARM7 Microcontroller

## 5.Pin Configuration

The following table describes the interfacing between the LPC2148 microcontroller and the peripherals used in this project.

## Hardware Pin Configuration

| Peripheral | LPC2148 Pin | Function |
|---|---|---|
| LDR Sensor | P0.28 (AD1.1) | Analog input |
| LCD Data Lines | P0.8 – P0.15 | D0–D7 |
| LCD RS | P0.4 | Register Select |
| LCD EN | P0.5 | Enable |
| LCD RW | P0.6 | Read/Write |
| Keypad Rows | P1.16 – P1.19 | Output |
| Keypad Columns | P1.20 – P1.23 | Input |
| External Interrupt | P0.14 (EINT0) | Interrupt input |
| Streetlight LED | P1.27 | Active HIGH output |
| RTC | Internal RTC | Time and Date |

Note: The streetlight LED uses active-low logic:

Logic LOW: LED ON
Logic HIGH: LED OFF

The RTC uses the LPC2148 internal RTC peripheral and does not require separate external GPIO connections.

## 6.Working Principle

1.The RTC maintains the current date and time.

2.The LDR sensor detects the surrounding environmental light intensity.

3.The ADC converts the analog LDR sensor output into a digital value.

4.An external interrupt (EINT0) is used to enter the configuration menu.

5.The user can modify RTC settings and streetlight ON/OFF timings using the keypad.

6.The microcontroller compares the current RTC time with the configured operating schedule.

7.Based on the operating schedule and LDR threshold, the streetlight is automatically switched ON or OFF.

8.The LCD displays the current time, date, illumination readings, and streetlight status.

## 7.Features

1.RTC-based time and date display.

2.Environmental light intensity detection using LDR.

3.ADC-based sensor data acquisition.

4.Configurable street light ON and OFF timings.

5.Keypad-based time and schedule configuration.

6.Interrupt-driven menu access.

7.Automatic street light control.


## 8.Project File Structure

| File | Description |
|---|---|
| `Main.c` | Main application and overall system control |
| `ADC.c` / `ADC.h` | ADC configuration and analog value reading |
| `ADC_defines.h` | ADC-related macro definitions |
| `delay.c` / `delay.h` | Delay functions |
| `INT.c` / `INT.h` | External interrupt handling |
| `KPM.c` / `KPM.h` | Keypad interfacing and key scanning |
| `KPM_defines.h` | Keypad-related macro definitions |
| `LCD.c` / `LCD.h` | LCD interfacing and display operations |
| `LCD_defines.h` | LCD-related macro definitions |
| `LED.c` / `LED.h` | Streetlight LED control |
| `Menu.c` / `Menu.h` | Menu handling and configuration |
| `RTC.c` / `RTC.h` | RTC operations and time/date management |
| `RTCedit.c` / `RTCedit.h` | RTC time, date and streetlight schedule editing |
| `defines.h` | Common macro definitions |
| `types.h` | User-defined data type definitions |
## 9. How to Run

1. Download or clone this repository.
2. Open the LPC2148 project in Keil µVision IDE.
3. Select the LPC2148 microcontroller.
4. Add all the required source and header files to the project.
5. Configure the project settings and build the application.
6. Generate the HEX file after successful compilation.
7. Flash the HEX file into the LPC2148 development board using Flash Magic.
8. Power ON the board and observe the RTC time, LDR readings, and streetlight status on the LCD.
9. Use the keypad to configure the streetlight ON and OFF timings.
10. Verify the automatic streetlight operation based on the configured time and environmental illumination.

## 10. Project Diagrams and Hardware Outputs
### 10.1 System Block Diagram

![System Block Diagram](block_diagram.png)

### 10.2 Proteus Simulation

![Proteus Simulation](Proteus%20Simulation.jpeg)

### 10.3 RTC Display

![RTC Display](RTC%20Display.jpeg)

 ## 11. Applications

- Automatic streetlight control in residential areas.
- Energy-efficient street lighting systems.
- Smart city lighting applications.
- Streetlight automation based on environmental illumination.
- Reducing unnecessary electricity consumption.

 ## 12. Future Enhancements

- Wireless monitoring and control using IoT.
- Remote configuration of streetlight timings.
- Real-time monitoring through a mobile application.
- Integration of additional sensors for improved automation.
- Monitoring and controlling multiple streetlights.

  ## 13. Conclusion

This project demonstrates the practical implementation of an embedded system using the LPC2148 ARM7 microcontroller. By integrating RTC, ADC, LDR, LCD, keypad, and external interrupt modules, the system provides an automated approach to streetlight management and helps reduce unnecessary energy consumption.

**Technologies Used:** Embedded C | ARM7 LPC2148 | Keil µVision | Flash Magic
