# ADC to PWM LED Controller (Bare-metal AVR)

This project demonstrates **bare-metal programming on the ATmega328P** (Arduino Uno) without using the Arduino core.  
It reads an analog value from an LDR (light-dependent resistor) using the ADC, maps the value to a percentage, and:  

- Sends the result over **UART** (9600 baud) using interrupt-driven USART.  
- Controls an LED with **PWM** brightness based on the sensor input.  

## Features
- Direct register-level programming (no Arduino libraries).  
- Integration of **ADC + USART + Timer0 PWM**.  
- Custom `map()` and `constrain()` functions.  
- Interrupt-driven USART transmission for efficient data output.  

## Hardware Setup
- **MCU**: ATmega328P (Arduino Uno compatible).  
- **LDR + Resistor**: forms a voltage divider connected to ADC5 (pin A5).  
- **LED**: connected to PD6 (OC0A pin) with a current-limiting resistor.  
- **USART**: TX pin (PD1) connected to PC via USB-to-Serial (Arduino Uno’s onboard USB works).

## Output
The UART prints ADC readings mapped to a percentage:
ADC VALUE : 0/100 %

Meanwhile, the LED brightness changes according to the LDR input.

## Why This Project?
This project was written to practice:
- Register-level AVR programming.  
- Using multiple peripherals in parallel (ADC, UART, Timers).  
- Writing compact, efficient embedded code without Arduino overhead.  

## License
MIT License — free to use, modify, and share.