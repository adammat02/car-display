# Car Display - OBD-II Project

This is a starter project for an automotive display system that communicates with a vehicle's OBD-II interface.

## Overview

This project provides a foundation for building a custom car display using an STM32G431 microcontroller. It interfaces with the vehicle's OBD-II port using an ELM327 adapter to retrieve diagnostic data, sensor readings, and other vehicle information.

## Hardware

- **Microcontroller**: STM32G431xx (Nucleo board)
- **OBD Interface**: ELM327 adapter (UART communication)
- **Communication**: USART for ELM327 connectivity

## Features

- ELM327 protocol implementation for OBD-II communication
- USART communication handling
- Queue-based data processing
- STM32 HAL driver integration
- Ready for display integration

## Project Structure

```
Core/
├── Inc/          # Header files
│   ├── elm327.h  # ELM327 OBD interface
│   ├── usart.h   # UART communication
│   ├── queue.h   # Data queue implementation
│   └── ...
└── Src/          # Source files
    ├── elm327.c
    ├── usart.c
    ├── queue.c
    ├── main.c
    └── ...
Drivers/          # STM32 HAL drivers and BSP
```

## Building

This project uses CMake with Ninja build system:

```bash
cd build/Debug
ninja
```

## Getting Started

1. Connect an ELM327 adapter to the UART pins of your STM32 board
2. Connect the ELM327 adapter to your vehicle's OBD-II port
3. Flash the firmware to your STM32 board
4. The system will communicate with the vehicle and retrieve diagnostic data

## Future Development

This is a starter project. Potential expansions include:

- Display driver integration (LCD/OLED)
- Real-time data visualization
- Custom gauge implementations
- Data logging
- Multiple PID (Parameter ID) monitoring
- Error code reading and clearing

## Notes

This project is generated using STM32CubeMX and configured for the STM32G431 microcontroller with ARM GCC toolchain.
