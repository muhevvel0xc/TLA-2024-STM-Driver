# TLA2024 STM32 Driver

<p align="center">
  <strong>A lightweight C driver for the TLA2024 analog-to-digital converter</strong><br>
  Designed for STM32 microcontrollers using the STM32 HAL.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-STM32-blue?style=flat-square" alt="Platform: STM32">
  <img src="https://img.shields.io/badge/Language-C-A8B9CC?style=flat-square&logo=c" alt="Language: C">
  <img src="https://img.shields.io/badge/Interface-I2C-orange?style=flat-square" alt="Interface: I2C">
  <img src="https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake" alt="Build: CMake">
  <img src="https://img.shields.io/badge/License-MIT-green?style=flat-square" alt="License: MIT">
</p>

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Hardware Requirements](#hardware-requirements)
- [Repository Structure](#repository-structure)
- [Hardware Connections](#hardware-connections)
- [Installation and Integration](#installation-and-integration)
- [Configuration](#configuration)
  - [I2C Address](#i2c-address)
  - [Data Rate](#data-rate)
  - [Programmable Gain Amplifier](#programmable-gain-amplifier)
  - [Input Channels](#input-channels)
- [API Reference](#api-reference)
- [Usage Examples](#usage-examples)
- [Conversion Timing](#conversion-timing)
- [Limitations](#limitations)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)
- [License](#license)

## Overview

`TLA-2024-STM-Driver` is a lightweight C driver for interfacing the **TLA2024 analog-to-digital converter (ADC)** with STM32 microcontrollers.

The driver communicates with the ADC over I2C using the **STM32 Hardware Abstraction Layer (HAL)**. It provides a reusable interface for configuring and reading analog signals, including single-shot and continuous conversion modes, input-channel selection, programmable gain, and data-rate configuration.

The project is intended for STM32 applications developed with STM32CubeMX and STM32CubeIDE.

## Features

- STM32 HAL I2C communication
- Single-shot and continuous conversion modes
- Four single-ended and four differential input configurations
- Six programmable input full-scale ranges
- Selectable data rates from 128 SPS to 3300 SPS
- Conversion-completion monitoring using the Cortex-M DWT cycle counter
- STM32 HAL status codes for communication and conversion errors
- CMake static-library target

## Hardware Requirements

| Component | Description |
|---|---|
| Microcontroller | STM32-series MCU |
| ADC | TLA2024 |
| Communication interface | I2C |
| Development environment | STM32CubeIDE / STM32CubeMX |
| Software dependency | STM32 HAL driver |
| Build system | CMake |

## Repository Structure

```text
TLA-2024-STM-Driver/
├── include/
│   └── tla2024.h
├── src/
│   └── tla2024.c
├── CMakeLists.txt
├── LICENSE
└── README.md
```

| File | Description |
|---|---|
| `include/tla2024.h` | Public API, configuration macros, data types, and function declarations |
| `src/tla2024.c` | I2C register operations and conversion-management implementation |
| `CMakeLists.txt` | CMake configuration for the static library |
| `LICENSE` | MIT license |

## Hardware Connections

The TLA2024 communicates with the STM32 through I2C.

| TLA2024 pin | Connection |
|---|---|
| `VDD` | Compatible supply voltage |
| `GND` | GND |
| `SDA` | STM32 I2C SDA |
| `SCL` | STM32 I2C SCL |
| `AIN0` | Analog input 0 |
| `AIN1` | Analog input 1 |
| `AIN2` | Analog input 2 |
| `AIN3` | Analog input 3 |
| `ADDR` | Connect as required for address selection: GND, VDD, or SCL |

> **Important:** Configure the I2C peripheral in STM32CubeMX or STM32CubeIDE before using the driver. Ensure that the ADC supply voltage, I2C logic levels, and analog input voltages comply with the device datasheet.

## Installation and Integration

### 1. Clone the repository

```bash
git clone https://github.com/muhevvel0xc/TLA-2024-STM-Driver.git
```

### 2. Add the driver to your STM32 project

Copy the `include` and `src` directories into your project, or add the repository as a Git submodule:

```bash
git submodule add https://github.com/muhevvel0xc/TLA-2024-STM-Driver.git Drivers/TLA2024
```

### 3. Configure I2C

In STM32CubeMX or STM32CubeIDE:

1. Enable an I2C peripheral.
2. Configure the SDA and SCL pins.
3. Select an I2C clock speed compatible with the ADC.
4. Ensure that the generated HAL I2C handle is available to the driver.

### 4. Include the driver header

```c
#include "tla2024.h"
```

The driver depends on STM32 HAL and the generated `i2c.h` header.

### 5. CMake integration

The repository provides a static library target named `tla2024`.

```cmake
add_subdirectory(Drivers/TLA-2024-STM-Driver)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    tla2024
)
```

The driver's CMake configuration links against the `stm32cubemx` target, which must be available in the parent STM32 project.

## Configuration

Configure the ADC using `tla2024_congif_t`.

The structure contains these fields:

| Field | Description |
|---|---|
| `i2c_address` | 7-bit I2C address of the TLA2024 |
| `conversion_delay` | Expected conversion duration in microseconds |
| `gain` | Programmable gain amplifier setting |
| `data_rate` | ADC conversion data rate |
| `hi2c` | Pointer to the STM32 HAL I2C handle |

> **API compatibility note:** The structure is named `tla2024_congif_t` in the current source API. The spelling is preserved here to match the existing code.

### I2C address

The ADC address depends on the electrical connection of the `ADDR` pin.

| Macro | ADDR connection | 7-bit address |
|---|---|---:|
| `TLA_ADDR_GND` | GND | `0x48` |
| `TLA_ADDR_VDD` | VDD | `0x49` |
| `TLA_ADDR_SCL` | SCL | `0x4B` |

The driver converts the 7-bit address into STM32 HAL address format using `TLA2024_I2C_HAL_ADDRESS(addr)`.

### Data rate

The driver supports the following conversion rates:

| Macro | Data rate | Approx. conversion time |
|---|---:|---:|
| `DATA_RATE_128SPS` | 128 SPS | 8681 µs |
| `DATA_RATE_250SPS` | 250 SPS | 4445 µs |
| `DATA_RATE_490SPS` | 490 SPS | 2268 µs |
| `DATA_RATE_920SPS` | 920 SPS | 1208 µs |
| `DATA_RATE_1600SPS` | 1600 SPS | 695 µs |
| `DATA_RATE_2400SPS` | 2400 SPS | 463 µs |
| `DATA_RATE_3300SPS` | 3300 SPS | 337 µs |

Ensure that `conversion_delay` is consistent with the selected data rate.

### Programmable gain amplifier

The PGA setting selects the ADC input full-scale range and affects the voltage represented by each count.

| Macro | Full-scale range | Resolution |
|---|---:|---:|
| `TLA2024_PGA_TWOTHIRDS` | ±6.144 V | 3 mV/LSB |
| `TLA2024_PGA_ONE` | ±4.096 V | 2 mV/LSB |
| `TLA2024_PGA_TWO` | ±2.048 V | 1 mV/LSB |
| `TLA2024_PGA_FOUR` | ±1.024 V | 0.5 mV/LSB |
| `TLA2024_PGA_EIGHT` | ±0.512 V | 0.25 mV/LSB |
| `TLA2024_PGA_SIXTEEN` | ±0.256 V | 0.125 mV/LSB |

> **Warning:** The PGA full-scale range does not override the IC's electrical input limits. Do not apply a voltage beyond the permitted supply-relative input range. In particular, the device input must not exceed `VDD + 0.3 V`. Consult the datasheet for the complete limits.

### Input channels

The TLA2024 supports four single-ended and four differential input configurations.

#### Single-ended inputs

Single-ended measurements are referenced to GND.

| Macro | Measurement |
|---|---|
| `TLA2024_AIN_0` | `AIN0 - GND` |
| `TLA2024_AIN_1` | `AIN1 - GND` |
| `TLA2024_AIN_2` | `AIN2 - GND` |
| `TLA2024_AIN_3` | `AIN3 - GND` |

#### Differential inputs

Differential measurements return the voltage difference between the selected input pair.

| Macro | Measurement |
|---|---|
| `TLA2024_AIN_DIFF_0_1` | `AIN0 - AIN1` |
| `TLA2024_AIN_DIFF_0_3` | `AIN0 - AIN3` |
| `TLA2024_AIN_DIFF_1_3` | `AIN1 - AIN3` |
| `TLA2024_AIN_DIFF_2_3` | `AIN2 - AIN3` |

## API Reference

All four public functions return `HAL_StatusTypeDef`.

### `TLA2024_init()`

Initializes the driver, checks whether the ADC responds at the configured I2C address, and enables the Cortex-M DWT cycle counter used by the conversion-timing mechanism.

```c
HAL_StatusTypeDef TLA2024_init(tla2024_congif_t *config);
```

- **`config`**: Pointer to the TLA2024 configuration structure.
- **Return values:** `HAL_OK` on success, `HAL_ERROR` for invalid configuration, or another HAL status returned by the I2C operation.

### `TLA2024_read_adc_single_ended()`

Performs a single-shot conversion on the selected input.

```c
HAL_StatusTypeDef TLA2024_read_adc_single_ended(
    tla2024_congif_t *config,
    uint16_t input_pin,
    int16_t *adc_raw
);
```

- **`config`**: Pointer to the ADC configuration.
- **`input_pin`**: Selected ADC input-channel macro.
- **`adc_raw`**: Pointer to the output variable for the signed ADC result.

Return values include `HAL_OK` on success, `HAL_ERROR` for invalid parameters or configuration, `HAL_TIMEOUT` if conversion does not complete within the expected timeout, and other HAL statuses for I2C errors.

The function configures single-shot operation, triggers a conversion, waits for completion, and reads the conversion register.

### `TLA2024_start_continuous()`

Starts continuous conversion on the selected input.

```c
HAL_StatusTypeDef TLA2024_start_continuous(
    tla2024_congif_t *config,
    uint16_t input_pin
);
```

- **`config`**: Pointer to the ADC configuration.
- **`input_pin`**: Selected ADC input-channel macro.

Returns `HAL_OK` when continuous conversion is configured successfully, `HAL_ERROR` for invalid parameters or configuration, or another HAL status for I2C errors.

### `TLA2024_read_adc_continuous()`

Reads the most recent conversion result in continuous mode without reconfiguring the ADC.

```c
HAL_StatusTypeDef TLA2024_read_adc_continuous(
    tla2024_congif_t *config,
    int16_t *adc_raw
);
```

- **`config`**: Pointer to the ADC configuration.
- **`adc_raw`**: Pointer to the output variable for the signed ADC result.

## Usage Examples

These examples assume that STM32 HAL and the `hi2c1` peripheral have been initialized.

### 1. Initialization and single-shot conversion

```c
#include "main.h"
#include "i2c.h"
#include "tla2024.h"

extern I2C_HandleTypeDef hi2c1;

tla2024_congif_t adc_config = {
    .i2c_address = TLA_ADDR_GND,
    .conversion_delay = TLA2024_CONVERSION_DELAY_US_1600SPS,
    .gain = TLA2024_PGA_TWO,
    .data_rate = DATA_RATE_1600SPS,
    .hi2c = &hi2c1
};

int16_t adc_raw = 0;

void TLA2024_Application_Init(void)
{
    if (TLA2024_init(&adc_config) == HAL_OK)
    {
        /* ADC initialized successfully. */
    }
}

void TLA2024_Read_Single(void)
{
    if (TLA2024_read_adc_single_ended(
            &adc_config,
            TLA2024_AIN_0,
            &adc_raw) == HAL_OK)
    {
        /* adc_raw contains the signed ADC measurement. */
    }
}
```

### 2. Continuous conversion

Continuous mode is useful when measurements are read repeatedly without triggering a new conversion for each read.

```c
int16_t adc_raw = 0;

void TLA2024_Continuous_Init(void)
{
    if (TLA2024_init(&adc_config) != HAL_OK)
    {
        return;
    }

    if (TLA2024_start_continuous(&adc_config, TLA2024_AIN_0) != HAL_OK)
    {
        return;
    }
}

void TLA2024_Continuous_Read(void)
{
    if (TLA2024_read_adc_continuous(&adc_config, &adc_raw) == HAL_OK)
    {
        /* Process the latest ADC measurement. */
    }
}
```

### 3. Convert raw ADC data to voltage

The driver returns the signed ADC result as an `int16_t`. To estimate the input voltage, multiply the raw result by the voltage-per-count resolution associated with the selected PGA setting.

```c
float adc_voltage = 0.0f;

void TLA2024_Calculate_Voltage(void)
{
    if (TLA2024_read_adc_single_ended(
            &adc_config,
            TLA2024_AIN_0,
            &adc_raw) == HAL_OK)
    {
        adc_voltage = (float)adc_raw * 0.001f;
    }
}
```

This example assumes `TLA2024_PGA_TWO`, which corresponds to approximately **1 mV per ADC count**. Use the resolution listed in the PGA table for other gain settings.

## Conversion Timing

The driver uses the Cortex-M **Data Watchpoint and Trace (DWT) cycle counter** to measure elapsed processor cycles.

The conversion timeout is calculated using:

```c
timeout_cycles = (SystemCoreClock * conversion_delay) / 1000000U;
```

In single-shot mode, the driver checks the ADC configuration register's **OS (Operational Status)** bit to determine whether conversion has completed. Once conversion is complete, the conversion register is read and the signed ADC result is extracted.

For reliable timing:

- The selected Cortex-M core must support the DWT cycle counter.
- `SystemCoreClock` must accurately represent the processor clock.
- `conversion_delay` must match the selected ADC data rate.

## Limitations and Important Notes

- The driver currently uses blocking STM32 HAL I2C operations.
- Initialize the I2C peripheral before calling driver functions.
- The configured I2C address must match the physical `ADDR` pin connection.
- The conversion-timing mechanism depends on the Cortex-M DWT cycle counter.
- `SystemCoreClock` must be configured correctly.
- The conversion delay must match the selected data rate.
- Continuous mode does not automatically provide a conversion-complete notification.
- DMA-based and interrupt-driven communication are not currently implemented.

## Troubleshooting

| Problem | Possible cause | Suggested solution |
|---|---|---|
| `HAL_ERROR` during initialization | Incorrect I2C address | Check the `ADDR` pin configuration |
| `HAL_BUSY` | I2C peripheral is busy | Check for other I2C operations using the same peripheral |
| `HAL_TIMEOUT` | I2C communication timeout | Check SDA, SCL, and peripheral configuration |
| Incorrect ADC readings | Incorrect PGA setting | Verify gain and input voltage |
| Conversion timeout | Incorrect delay or clock configuration | Check the data rate, `conversion_delay`, and `SystemCoreClock` |
| DWT-related issues | Unsupported or disabled cycle counter | Verify the target Cortex-M implementation |

## Future Improvements

Potential enhancements include:

- DMA-based I2C communication
- Interrupt-driven conversion handling
- Non-blocking conversion APIs
- Multiple ADC-instance management
- Improved error reporting
- Additional application examples
- Unit tests and hardware validation

## Contributing

Contributions, bug reports, and feature requests are welcome.

1. Fork the repository.
2. Create a feature branch.
3. Implement your changes.
4. Test the implementation on compatible hardware.
5. Submit a pull request.

Please follow the existing coding style and maintain compatibility with STM32 HAL.

## License

This project is licensed under the MIT License. See the [`LICENSE`](LICENSE) file for details.

## Author

**Metehan Kemal KAYAALP**  
GitHub: [@muhevvel0xc](https://github.com/muhevvel0xc)

Mail: metehankemalkayaalp@gmail.com

## Repository

[https://github.com/muhevvel0xc/TLA-2024-STM-Driver](https://github.com/muhevvel0xc/TLA-2024-STM-Driver)

<p align="center">
  <em>Developed for STM32-based embedded systems.</em>
</p>
