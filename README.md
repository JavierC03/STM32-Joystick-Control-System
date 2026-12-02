# STM32 Joystick-Based Control System

## 1. Project Overview

This project implements an analog joystick-based control system using the **STM32 NUCLEO-F401RE** development board.

The system reads the two analog axes (X and Y) of a joystick and identifies its movement direction. Based on the joystick position, four independent PWM signals are generated to control the brightness of four LEDs.

The joystick movement is divided into nine possible positions:

- Center.
- Up, Down, Left and Right.
- Up-Left, Up-Right, Down-Left and Down-Right.

Additionally, the joystick's integrated push button controls an active buzzer. The buzzer remains activated while the button is pressed and turns off when the button is released.

The main purpose of this project is to apply and consolidate Embedded Systems programming concepts using STM32 peripherals and modular C programming.

## 2. Hardware Components

The following components are used:

- STM32 NUCLEO-F401RE development board.
- Analog joystick module with two axes and an integrated push button.
- 4 LEDs.
- Current-limiting resistors for the LEDs.
- Active buzzer.
- Breadboard and jumper wires.
- USB connection for programming and power supply.

The components are based on the available ELEGOO kits.

## 3. Hardware Connections

### Joystick

| Joystick Pin | STM32 Pin | Function |
|---|---|---|
| VRx | PA0 | X-axis analog input (ADC1_IN0) |
| VRy | PA1 | Y-axis analog input (ADC1_IN1) |
| SW | PA4 | Push button input |
| VCC | 3.3V | Power supply |
| GND | GND | Ground |

The push button uses an internal pull-up resistor and active-low logic. When pressed, the signal is connected to GND.

### LEDs

| LED | STM32 Pin | Timer Channel |
|---|---|---|
| Up | PA6 | TIM3_CH1 |
| Down | PA7 | TIM3_CH2 |
| Left | PB0 | TIM3_CH3 |
| Right | PB1 | TIM3_CH4 |

Each LED is connected through a current-limiting resistor.

### Buzzer

| Buzzer Pin | STM32 Pin |
|---|---|
| Signal | PC1 |
| GND | GND |

The active buzzer is controlled through a GPIO output configured in push-pull mode.

## 4. STM32CubeMX Configuration

The peripheral configuration was performed using **STM32CubeMX**.

### ADC1

ADC1 is used to acquire the analog signals from the joystick axes.

- Resolution: 12 bits.
- Input channels: ADC1_IN0 (PA0) and ADC1_IN1 (PA1).
- Conversion mode: Single conversion.
- Continuous conversion: Disabled.
- Trigger source: Software.
- Data alignment: Right.
- Sampling time: 3 ADC cycles.

The two axes are acquired independently by selecting the corresponding ADC channel before each conversion.

### GPIO

The following GPIO configurations are used:

| Pin | Mode | Configuration |
|---|---|---|
| PA4 | Input | Pull-up |
| PC1 | Output | Push-pull, Low speed |

### TIM3 - PWM Generation

TIM3 generates four independent PWM signals to control the LEDs.

Configuration:

- Timer clock: 84 MHz.
- Prescaler (PSC): 327.
- Auto-reload register (ARR): 255.
- Counter mode: Up.
- Clock division: DIV1.
- PWM mode: PWM Mode 1.
- Output polarity: High.
- PWM frequency: Approximately 1 kHz.
- Resolution: 8 bits (0-255).

All four channels share the same frequency and period, but each channel has an independent duty cycle.

### USART2

USART2 is initialized using the default STM32CubeMX configuration.

## 5. Software Architecture

The firmware is organized into independent modules to improve readability, maintainability and code organization.

Each module separates its declarations (`.h`) from its implementation (`.c`).

| File | Description |
|---|---|
| `main.c` | System initialization and main application loop. Coordinates all modules. |
| `joystick.h / joystick.c` | Acquires the analog values of the joystick axes and reads the push button state. |
| `position_detector.h / position_detector.c` | Processes ADC readings, determines movement directions and calculates the corresponding PWM values. |
| `pwm.h / pwm.c` | Updates the four PWM channels of TIM3. |
| `buzzer.h / buzzer.c` | Controls the active buzzer through GPIO. |

### Main Application Flow

The firmware starts automatically after powering up the board.

The main application performs the following operations:

1. Initializes the HAL library and system clock.
2. Initializes the configured peripherals.
3. Starts the four PWM channels of TIM3.
4. Enters an infinite main loop.
5. Reads the joystick push button state.
6. Acquires the analog values of the X and Y axes.
7. Activates or deactivates the buzzer depending on the button state.
8. Processes the ADC readings to determine the joystick position.
9. Calculates the four corresponding PWM duty cycles.
10. Updates the TIM3 channels.
11. Repeats the process continuously.

## 6. Joystick Position Detection and PWM Calculation

The joystick provides two analog signals corresponding to its X and Y axes.

Each axis is read using the 12-bit ADC, providing values between 0 and 4095.

### Dead Zone

To avoid unwanted LED activation caused by small ADC fluctuations around the joystick's center position, a dead zone is implemented.

The following thresholds are used for both axes:

- ADC value below 2000: One movement direction is detected.
- ADC value between 2000 and 2100: Dead zone.
- ADC value above 2100: Opposite movement direction is detected.

The 100-count interval between the two thresholds prevents small variations around the center position from activating the LEDs.

### PWM Calculation

The displacement magnitude determines the brightness of the corresponding LED.

The PWM duty cycle is calculated proportionally using the following expression:

$$
PWM = \frac{|ADC - Threshold|}{Maximum\ Displacement} \times 255
$$

The resulting value is converted to an 8-bit integer.

Therefore:

- No displacement outside the dead zone: PWM = 0.
- Maximum displacement: PWM approaches 255.
- Intermediate displacement: PWM is proportional to joystick movement.

The sign of the displacement determines which LED channel is activated, while its magnitude determines the corresponding brightness.

### Diagonal Movements

Since both axes are processed independently, two PWM channels can operate simultaneously.

For example, when the joystick is moved diagonally, the corresponding horizontal and vertical LED channels are activated at the same time.

This allows the system to identify and represent all eight movement directions, in addition to the center position.

## 7. Polling-Based Operation

The firmware uses a **polling-based approach** to continuously monitor the joystick inputs.

Instead of using interrupts or DMA, the main application loop periodically reads the analog axes and push button state.

This approach was selected to keep the firmware simple and provide continuous control over the system outputs.

An important aspect of this design is the buzzer operation.

The push button is checked on every iteration of the main loop. When the button is pressed, the buzzer is activated. When the button is released, the buzzer is deactivated during the next polling iteration.

This ensures that the buzzer only sounds while the user holds down the joystick button.


## 8. Development Environment

- **Microcontroller:** STM32F401RE.
- **Development Board:** NUCLEO-F401RE.
- **Programming Language:** C.
- **Configuration Tool:** STM32CubeMX.
- **Firmware Library:** STM32 HAL.
- **PWM Timer:** TIM3.
- **Analog-to-Digital Converter:** ADC1.

---
