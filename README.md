TLA-2024-STM-Driver

<p align="center">
  **A Lightweight TLA2024 ADC Driver for STM32 Microcontrollers**
</p>
<p align="center">
  <img src="https://img.shields.io/badge/Platform-STM32-blue?style=flat-square" />
  <img src="https://img.shields.io/badge/Language-C-A8B9CC?style=flat-square&logo=c" />
  <img src="https://img.shields.io/badge/Interface-I2C-orange?style=flat-square" />
  <img src="https://img.shields.io/badge/Build-CMake-064F8C?style=flat-square&logo=cmake" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=flat-square" />
</p>

Overview

TLA-2024-STM-Driver is a lightweight C driver library developed to interface the TLA2024 analog-to-digital converter (ADC) with STM32 microcontrollers.

The driver provides an easy-to-use interface for configuring and reading analog signals through the I2C communication protocol. It is designed to work with the STM32 Hardware Abstraction Layer (HAL), making it suitable for projects developed using STM32CubeMX and STM32CubeIDE.

The implementation provides both single-shot and continuous conversion modes, configurable input channels, programmable gain settings, and selectable data rates.

The main goal of this project is to provide a reusable and straightforward interface for integrating the TLA2024 ADC into STM32-based embedded systems.

Features

* I2C Communication: Uses STM32 HAL I2C functions for communication with the ADC.
* Single-Shot Conversion: Performs an individual ADC conversion whenever a measurement is requested.
* Continuous Conversion: Configures the ADC to continuously convert the selected input channel.
* Multiple Input Channels: Supports four single-ended and four differential input configurations.
* Programmable Gain Amplifier (PGA): Provides six programmable input full-scale ranges.
* Configurable Data Rate: Supports data rates from 128 SPS up to 3300 SPS.
* Conversion Monitoring: Uses the Cortex-M DWT cycle counter to monitor ADC conversion completion.
* Error Handling: Returns STM32 HAL status codes for communication and conversion operations.
* CMake Integration: Provides a static library target for easy integration into STM32 projects.

Hardware Requirements

The following hardware is required:

Component	Description
Microcontroller	STM32 series MCU
ADC	TLA2024
Communication	I2C
Development Environment	STM32CubeIDE / STM32CubeMX
Software Dependency	STM32 HAL Driver
Build System	CMake

Hardware Connections

The TLA2024 communicates with the STM32 through an I2C interface.

TLA2024 Pin	STM32 Connection
VDD	Compatible supply voltage
GND	GND
SDA	I2C SDA
SCL	I2C SCL
AIN0	Analog input 0
AIN1	Analog input 1
AIN2	Analog input 2
AIN3	Analog input 3
ADDR	GND, VDD or SCL

Important: Configure the I2C peripheral in STM32CubeMX before using the driver. Ensure that the ADC supply voltage, I2C logic levels, and input voltage ranges comply with the device datasheet.

Repository Structure

TLA-2024-STM-Driver/
│
├── include/
│   └── tla2024.h
│
├── src/
│   └── tla2024.c
│
├── CMakeLists.txt
├── LICENSE
└── README.md

File Descriptions

File	Description
include/tla2024.h	Public driver interface, configuration macros, data types and function declarations.
src/tla2024.c	Driver implementation, I2C register operations and conversion management.
CMakeLists.txt	CMake configuration for building the driver as a static library.
LICENSE	MIT license information.

Installation and Integration

1. Clone the Repository

git clone https://github.com/muhevvel0xc/TLA-2024-STM-Driver.git

2. Add the Driver to Your STM32 Project

Copy the include and src directories into your STM32 project or add the repository as a Git submodule.

git submodule add https://github.com/muhevvel0xc/TLA-2024-STM-Driver.git Drivers/TLA2024

3. Configure STM32 I2C

Open STM32CubeMX or STM32CubeIDE and configure an I2C peripheral.

Make sure that:

* The I2C peripheral is enabled.
* SDA and SCL pins are correctly configured.
* The I2C clock speed is compatible with the ADC.
* The generated HAL I2C handle is available to the driver.

4. Include the Driver Header

Include the following header in your application:

#include "tla2024.h"

The driver depends on STM32 HAL and the generated i2c.h header.

5. CMake Integration

The repository provides a CMake static library target named tla2024.

The driver can be integrated into a CMake-based STM32 project using:

add_subdirectory(Drivers/TLA-2024-STM-Driver)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    tla2024
)

The driver CMake configuration links against the stm32cubemx target, so this target must be available in the parent STM32 project.

Configuration

Before using the driver, create and initialize a tla2024_congif_t configuration structure.

The structure contains the following parameters:

Parameter	Description
i2c_address	7-bit I2C address of the TLA2024 device.
conversion_delay	Expected conversion duration in microseconds.
gain	Programmable gain amplifier configuration.
data_rate	ADC conversion data rate.
hi2c	Pointer to the STM32 HAL I2C handle.

I2C Address Configuration

The ADC address depends on the electrical connection of the ADDR pin.

Available address definitions:

Macro	ADDR Connection	7-bit Address
TLA_ADDR_GND	GND	0x48
TLA_ADDR_VDD	VDD	0x49
TLA_ADDR_SCL	SCL	0x4B

The driver automatically converts the 7-bit address into the STM32 HAL I2C address format using:

TLA2024_I2C_HAL_ADDRESS(addr)

Data Rate Configuration

The driver supports the following conversion rates:

Macro	Data Rate	Approx. Conversion Time
DATA_RATE_128SPS	128 SPS	8681 µs
DATA_RATE_250SPS	250 SPS	4445 µs
DATA_RATE_490SPS	490 SPS	2268 µs
DATA_RATE_920SPS	920 SPS	1208 µs
DATA_RATE_1600SPS	1600 SPS	695 µs
DATA_RATE_2400SPS	2400 SPS	463 µs
DATA_RATE_3300SPS	3300 SPS	337 µs

Programmable Gain Amplifier (PGA)

The PGA configuration determines the ADC input full-scale range and measurement resolution.

Macro	Full-Scale Range	Resolution
TLA2024_PGA_TWOTHIRDS	±6.144 V	3 mV/LSB
TLA2024_PGA_ONE	±4.096 V	2 mV/LSB
TLA2024_PGA_TWO	±2.048 V	1 mV/LSB
TLA2024_PGA_FOUR	±1.024 V	0.5 mV/LSB
TLA2024_PGA_EIGHT	±0.512 V	0.25 mV/LSB
TLA2024_PGA_SIXTEEN	±0.256 V	0.125 mV/LSB

Warning: The PGA full-scale range does not override the electrical input limitations of the IC. Never apply an input voltage exceeding the permitted supply-relative input voltage. In particular, the device input must not exceed VDD + 0.3 V.

API Reference

The driver provides four public functions.

1. TLA2024_init()

Initializes the driver and checks whether the ADC responds to the configured I2C address.

HAL_StatusTypeDef TLA2024_init(tla2024_congif_t* config);

Parameters:

* config: Pointer to the TLA2024 configuration structure.

Return value:

* HAL_OK: Initialization successful.
* HAL_ERROR: Invalid configuration.
* Other HAL status codes: Returned from the underlying I2C operation.

This function also enables the Cortex-M DWT cycle counter used by the conversion timing mechanism.

2. TLA2024_read_adc_single_ended()

Performs a single-shot conversion on the selected ADC input.

HAL_StatusTypeDef TLA2024_read_adc_single_ended(
    tla2024_congif_t *config,
    uint16_t input_pin,
    int16_t *adc_raw
);

Parameters:

* config: Pointer to the TLA2024 configuration structure.
* input_pin: Selected ADC input channel.
* adc_raw: Pointer to the variable where the signed ADC result is stored.

Return value:

* HAL_OK: Conversion completed successfully.
* HAL_ERROR: Invalid parameter or configuration.
* HAL_TIMEOUT: Conversion did not complete within the expected timeout.
* Other HAL status codes: I2C communication errors.

This function configures the ADC for single-shot operation, triggers a conversion, waits for conversion completion and reads the conversion register.

3. TLA2024_start_continuous()

Starts continuous conversion on the selected ADC input.

HAL_StatusTypeDef TLA2024_start_continuous(
    tla2024_congif_t *config,
    uint16_t input_pin
);

Parameters:

* config: Pointer to the TLA2024 configuration structure.
* input_pin: Selected ADC input channel.

Return value:

* HAL_OK: Continuous conversion configuration successful.
* HAL_ERROR: Invalid configuration or parameter.
* Other HAL status codes: I2C communication errors.

Once configured, the ADC continuously converts the selected channel.

4. TLA2024_read_adc_continuous()

Reads the most recent ADC conversion result in continuous mode.

HAL_StatusTypeDef TLA2024_read_adc_continuous(
    tla2024_congif_t *config,
    int16_t *adc_raw
);

Parameters:

* config: Pointer to the TLA2024 configuration structure.
* adc_raw: Pointer to the variable where the signed ADC result is stored.

Return value:

* HAL_OK: ADC register read successfully.
* HAL_ERROR: Invalid parameter or configuration.
* Other HAL status codes: I2C communication errors.

This function reads the conversion register without reconfiguring the ADC.

Input Channel Configuration

The TLA2024 provides four analog input channels that can be configured as single-ended or differential inputs.

Single-Ended Inputs

Single-ended measurements are referenced to GND.

Macro	Measurement
TLA2024_AIN_0	AIN0 - GND
TLA2024_AIN_1	AIN1 - GND
TLA2024_AIN_2	AIN2 - GND
TLA2024_AIN_3	AIN3 - GND

Differential Inputs

Differential measurements calculate the voltage difference between two analog inputs.

Macro	Measurement
TLA2024_AIN_DIFF_0_1	AIN0 - AIN1
TLA2024_AIN_DIFF_0_3	AIN0 - AIN3
TLA2024_AIN_DIFF_1_3	AIN1 - AIN3
TLA2024_AIN_DIFF_2_3	AIN2 - AIN3

Usage Examples

Example 1: Initialization and Single-Shot Conversion

The following example demonstrates how to initialize the TLA2024 and read an analog input using single-shot conversion mode.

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
        // ADC initialized successfully.
    }
}
void TLA2024_Read_Single(void)
{
    if (TLA2024_read_adc_single_ended(
            &adc_config,
            TLA2024_AIN_0,
            &adc_raw) == HAL_OK)
    {
        // adc_raw contains the signed ADC measurement.
    }
}

Example 2: Continuous Conversion

Continuous conversion is useful when measurements need to be read repeatedly without triggering a new conversion for every read operation.

#include "tla2024.h"
int16_t adc_raw = 0;
void TLA2024_Continuous_Init(void)
{
    if (TLA2024_init(&adc_config) != HAL_OK)
    {
        return;
    }
    if (TLA2024_start_continuous(
            &adc_config,
            TLA2024_AIN_0) != HAL_OK)
    {
        return;
    }
}
void TLA2024_Continuous_Read(void)
{
    if (TLA2024_read_adc_continuous(
            &adc_config,
            &adc_raw) == HAL_OK)
    {
        // Process the latest ADC measurement.
    }
}

Example 3: Converting ADC Raw Data to Voltage

The driver returns a signed ADC measurement in int16_t format.

For voltage calculation, multiply the raw ADC result by the corresponding voltage-per-bit resolution.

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

The example above assumes that TLA2024_PGA_TWO is selected, corresponding to approximately 1 mV per ADC count.

For other PGA settings, use the appropriate resolution from the PGA table.

Internal Driver Architecture

The driver implementation is divided into several functional layers.

I2C Register Access

Two internal functions handle register communication:

* tla2024_write_register(): Writes a 16-bit value to an ADC register.
* tla2024_read_register(): Reads a 16-bit value from an ADC register.

These functions use STM32 HAL I2C master transmit and receive operations.

Conversion Timing

The driver uses the Cortex-M DWT cycle counter to measure elapsed processor cycles.

The conversion timeout is calculated using:

timeout_cycles =
    (SystemCoreClock * conversion_delay) / 1000000U;

This approach allows the driver to monitor conversion timing using the configured processor clock.

Conversion Completion

In single-shot mode, the driver checks the ADC configuration register’s OS (Operational Status) bit to determine whether conversion has completed.

Once conversion is complete, the conversion register is read and the signed ADC result is extracted.

Important Notes and Limitations

* The driver currently uses blocking STM32 HAL I2C operations.
* The I2C peripheral must be initialized before calling driver functions.
* The ADC address must match the physical ADDR pin connection.
* The DWT cycle counter must be supported by the selected Cortex-M core.
* The SystemCoreClock value must correctly represent the processor clock frequency.
* The configured conversion delay should match the selected ADC data rate.
* Continuous conversion mode does not automatically provide a new conversion-complete notification.
* The driver does not currently implement DMA or interrupt-driven ADC communication.

Troubleshooting

Problem	Possible Cause	Suggested Solution
HAL_ERROR during initialization	Incorrect I2C address	Check ADDR pin configuration.
HAL_BUSY	I2C peripheral is busy	Check other I2C operations.
HAL_TIMEOUT	I2C communication timeout	Check SDA, SCL and peripheral configuration.
Incorrect ADC readings	Incorrect PGA configuration	Verify the selected gain and input voltage.
Conversion timeout	Incorrect conversion delay or clock configuration	Check data rate and SystemCoreClock.
DWT-related issues	Unsupported or disabled cycle counter	Verify the target Cortex-M implementation.

Future Improvements

Potential future enhancements include:

* DMA-based I2C communication.
* Interrupt-driven conversion handling.
* Non-blocking conversion APIs.
* Multiple ADC instance management.
* Improved error reporting.
* Additional application examples.
* Unit testing and hardware validation.

Contributing

Contributions, bug reports and feature requests are welcome.

To contribute:

1. Fork the repository.
2. Create a new feature branch.
3. Implement your changes.
4. Test your implementation on compatible hardware.
5. Submit a pull request.

Please keep the code compatible with STM32 HAL and follow the existing coding style.

License

This project is licensed under the MIT License.

See the LICENSE file for more information.

Author

Metehan Kemal KAYAALP

GitHub: @muhevvel0xc

Repository

https://github.com/muhevvel0xc/TLA-2024-STM-Driver

⸻

<p align="center">
  Developed for STM32-based embedded systems.
</p>