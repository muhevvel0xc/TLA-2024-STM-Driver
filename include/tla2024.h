#ifndef TLA2024_H
#define TLA2024_H

#ifdef __cplusplus
extern "C"
{
#endif

/* -------------------------------------------------------------------------- */
/*  tla2024.c — TLA2024 ADC driver                                            */
/*  Author: Metehan Kemal KAYAALP                                             */
/*  Date: 03.11.2026                                                          */
/* -------------------------------------------------------------------------- */

#include <stdint.h>
#include "i2c.h"

/**
 * @defgroup TLA2024 TLA2024 ADC Driver
 * @brief Driver definitions for the TLA2024 analog-to-digital converter.
 */


/**
 * @defgroup TLA2024_Address I2C Addresses
 * @brief I2C addresses selected by the ADDR pin connection.
 * @ingroup TLA2024
 * @{
 */

#define TLA_ADDR_GND                        ((1U << 6) | (1U << 3))                         // 1001000
#define TLA_ADDR_VDD                        ((1U << 6) | (1U << 3) | (1U << 0))             // 1001001
#define TLA_ADDR_SCL                        ((1U << 6) | (1U << 3) | (1U << 1) | (1U << 0)) // 1001011

/** @} */


/**
 * @brief Convert a 7-bit I2C address to STM32 HAL address format.
 */
#define TLA2024_I2C_HAL_ADDRESS(addr)       ((uint16_t)((addr) << 1U))


/**
 * @defgroup TLA2024_Timing macros definition
 * @brief timeout constants.
 * @ingroup TLA2024
 * @{
 */

#define TLA2024_I2C_TIMEOUT                 25                                              // Timeout for I2C operations
#define TLA2024_INIT_TRIALS                 5                                               // Number of initialization trials
#define SECOND_TO_MICROSECOND               1000000U                                        // Conversion factor from seconds to microseconds
#define TLA2024_MODE_SWITCH_TIMEOUT_US      10000U                                          // Mode switch timeout constant
#define TLA2024_CONVERSION_TIMEOUT_MARGE_US 200U                                            // Single-shot startup and status-polling margin, us

/** @} */


/**
 * @defgroup TLA2024_RegisterPointer Register Pointers
 * @brief Register pointer values and masks.
 * @ingroup TLA2024
 * @{
 */

#define TLA2024_REG_POINTER_MASK            (1U << 0)
#define TLA2024_REG_POINTER_CONVERT         (0U)
#define TLA2024_REG_POINTER_CONFIG          (1U << 0)

#define TLA2024_SHIFT_REGISTER_CONSTANT     4

/** @} */



/**
 * @defgroup TLA2024_Configuration Configuration Register
 * @brief Configuration register masks and field values.
 * @ingroup TLA2024
 * @{
 */


/* OS — Bit 15 */
#define TLA2024_REG_CONFIG_OS_MASK          (1U << 15)
#define TLA2024_REG_CONFIG_OS_SINGLE        (1U << 15)
#define TLA2024_REG_CONFIG_OS_BUSY          (0U)
#define TLA2024_REG_CONFIG_OS_NOTBUSY       (1U << 15)

/* MUX — Bits 14:12 */
#define TLA2024_REG_CONFIG_MUX_MASK         ((1U << 14) | (1U << 13) | (1U << 12))

/* Differential inputs */
#define TLA2024_REG_CONFIG_MUX_DIFF_0_1     (0U)                                            // 000
#define TLA2024_REG_CONFIG_MUX_DIFF_0_3     (1U << 12)                                      // 001
#define TLA2024_REG_CONFIG_MUX_DIFF_1_3     (1U << 13)                                      // 010
#define TLA2024_REG_CONFIG_MUX_DIFF_2_3     ((1U << 13) | (1U << 12))                       // 011

/* Ground-referenced inputs */
#define TLA2024_REG_CONFIG_MUX_SINGLE_0     (1U << 14)                                      // 100
#define TLA2024_REG_CONFIG_MUX_SINGLE_1     ((1U << 14) | (1U << 12))                       // 101
#define TLA2024_REG_CONFIG_MUX_SINGLE_2     ((1U << 14) | (1U << 13))                       // 110
#define TLA2024_REG_CONFIG_MUX_SINGLE_3     ((1U << 14) | (1U << 13) | (1U << 12))          // 111

/* PGA — Bits 11:9 */
#define TLA2024_REG_CONFIG_PGA_MASK         ((1U << 11) | (1U << 10) | (1U << 9))

#define TLA2024_REG_CONFIG_PGA_6_144V       (0U)                                            // 000
#define TLA2024_REG_CONFIG_PGA_4_096V       (1U << 9)                                       // 001
#define TLA2024_REG_CONFIG_PGA_2_048V       (1U << 10)                                      // 010
#define TLA2024_REG_CONFIG_PGA_1_024V       ((1U << 10) | (1U << 9))                        // 011
#define TLA2024_REG_CONFIG_PGA_0_512V       (1U << 11)                                      // 100
#define TLA2024_REG_CONFIG_PGA_0_256V       ((1U << 11) | (1U << 9))                        // 101

/* Mode — Bit 8 */
#define TLA2024_REG_CONFIG_MODE_MASK        (1U << 8)
#define TLA2024_REG_CONFIG_MODE_CONTIN      (0U)
#define TLA2024_REG_CONFIG_MODE_SINGLE      (1U << 8)

/* Data rate — Bits 7:5 */
#define TLA2024_REG_CONFIG_DR_MASK          ((1U << 7) | (1U << 6) | (1U << 5))

#define TLA2024_REG_CONFIG_DR_128SPS        (0U)                                            // 000
#define TLA2024_REG_CONFIG_DR_250SPS        (1U << 5)                                       // 001
#define TLA2024_REG_CONFIG_DR_490SPS        (1U << 6)                                       // 010
#define TLA2024_REG_CONFIG_DR_920SPS        ((1U << 6) | (1U << 5))                         // 011
#define TLA2024_REG_CONFIG_DR_1600SPS       (1U << 7)                                       // 100
#define TLA2024_REG_CONFIG_DR_2400SPS       ((1U << 7) | (1U << 5))                         // 101
#define TLA2024_REG_CONFIG_DR_3300SPS       ((1U << 7) | (1U << 6))                         // 110

/* Reserved — Bits 4:0 */
#define TLA2024_REG_CONFIG_RESERVED_MASK    ((1U << 4) | (1U << 3) | (1U << 2) | (1U << 1) | (1U << 0))

/* Required write value: 00011 */
#define TLA2024_REG_CONFIG_RESERVED_VALUE   ((1U << 1) | (1U << 0))


/** @} */


/**
 * @defgroup TLA2024 ADC input pins
 * @brief ADC input pin macros definition.
 * @ingroup TLA2024
 * @{
 */

#define TLA2024_AIN_0           TLA2024_REG_CONFIG_MUX_SINGLE_0                             // AIN0 and GND
#define TLA2024_AIN_1           TLA2024_REG_CONFIG_MUX_SINGLE_1                             // AIN1 and GND
#define TLA2024_AIN_2           TLA2024_REG_CONFIG_MUX_SINGLE_2                             // AIN2 and GND
#define TLA2024_AIN_3           TLA2024_REG_CONFIG_MUX_SINGLE_3                             // AIN3 and GND

#define TLA2024_AIN_DIFF_0_1    TLA2024_REG_CONFIG_MUX_DIFF_0_1                             // AIN0 and AIN1
#define TLA2024_AIN_DIFF_0_3    TLA2024_REG_CONFIG_MUX_DIFF_0_3                             // AIN0 and AIN3
#define TLA2024_AIN_DIFF_1_3    TLA2024_REG_CONFIG_MUX_DIFF_1_3                             // AIN1 and AIN3
#define TLA2024_AIN_DIFF_2_3    TLA2024_REG_CONFIG_MUX_DIFF_2_3                             // AIN2 and AIN3

/** @} */


/**
 * @defgroup TLA2024 Data Rate values macros
 * @brief Data Rate pointer values.
 * @ingroup TLA2024
 * @{
 */

#define DATA_RATE_128SPS        TLA2024_REG_CONFIG_DR_128SPS
#define DATA_RATE_250SPS        TLA2024_REG_CONFIG_DR_250SPS
#define DATA_RATE_490SPS        TLA2024_REG_CONFIG_DR_490SPS
#define DATA_RATE_920SPS        TLA2024_REG_CONFIG_DR_920SPS
#define DATA_RATE_1600SPS       TLA2024_REG_CONFIG_DR_1600SPS
#define DATA_RATE_2400SPS       TLA2024_REG_CONFIG_DR_2400SPS
#define DATA_RATE_3300SPS       TLA2024_REG_CONFIG_DR_3300SPS


/** @} */


/**
 * @defgroup TLA2024 conversion delay values macros
 * @brief Conversion delay constant values, Wait at least t = 1 / DR ± 10% for the conversion to complete.
 * @ingroup TLA2024
 * @{
 */

#define TLA2024_CONVERSION_DELAY_US_128SPS     (8681U)                                      // t = 8681 us
#define TLA2024_CONVERSION_DELAY_US_250SPS     (4445U)                                      // t = 4445 us
#define TLA2024_CONVERSION_DELAY_US_490SPS     (2268U)                                      // t = 2268 us
#define TLA2024_CONVERSION_DELAY_US_920SPS     (1208U)                                      // t = 1208 us
#define TLA2024_CONVERSION_DELAY_US_1600SPS    (695U)                                       // t = 695 us
#define TLA2024_CONVERSION_DELAY_US_2400SPS    (463U)                                       // t = 463 us
#define TLA2024_CONVERSION_DELAY_US_3300SPS    (337U)                                       // t = 337 us

/** @} */


/**
 * @defgroup TLA2024 Programmable Gain Amplifier Configuration macros
 * @brief Programmable Gain Amplifier configuration values. 
 * @details The ADC input range (or gain) can be changed via the following
 * functions, but be careful This parameter expresses the full-scale range of the ADC scaling.
 * Do not apply more than VDD + 0.3 V to this IC, Setting these values incorrectly may destroy your ADC!.
 * @ingroup TLA2024
 * @{
 */

#define TLA2024_PGA_TWOTHIRDS   TLA2024_REG_CONFIG_PGA_6_144V                               // 2/3x gain +/- 6.144V  1 bit = 3mV
#define TLA2024_PGA_ONE         TLA2024_REG_CONFIG_PGA_4_096V                               // 1x gain   +/- 4.096V  1 bit = 2mV
#define TLA2024_PGA_TWO         TLA2024_REG_CONFIG_PGA_2_048V                               // 2x gain   +/- 2.048V  1 bit = 1mV
#define TLA2024_PGA_FOUR        TLA2024_REG_CONFIG_PGA_1_024V                               // 4x gain   +/- 1.024V  1 bit = 0.5mV
#define TLA2024_PGA_EIGHT       TLA2024_REG_CONFIG_PGA_0_512V                               // 8x gain   +/- 0.512V  1 bit = 0.25mV
#define TLA2024_PGA_SIXTEEN     TLA2024_REG_CONFIG_PGA_0_256V                               // 16x gain  +/- 0.256V  1 bit = 0.125mV

/** @} */



/**
 * @defgroup TLA2024_API Driver API
 * @brief Public types and functions provided by the TLA2024 driver.
 * @ingroup TLA2024
 * @{
 */


/** @brief I2C configuration and runtime state for a TLA2024 device. */
typedef struct {

    uint16_t i2c_address;       // 7-bit I2C address
    uint32_t conversion_delay;  // Conversion duration/timeout, us
    uint16_t gain;              // PGA gain constant
    uint16_t data_rate;         // DR register bits
    I2C_HandleTypeDef *hi2c;    // I2C handle

}tla2024_congif_t;



/** @brief Initialize a TLA2024 device instance.
 * @param[in] config IC configure parameters.
 * @return HAL status code.
 */
HAL_StatusTypeDef TLA2024_init(tla2024_congif_t* config);


/** @brief Start continuous conversion ADC channel.
 * @param[in] config IC configure parameters struct.
 * @param[in] input_pin ADC input pin number.
 * @return HAL status code.
 */
HAL_StatusTypeDef TLA2024_start_continuous(tla2024_congif_t *config, uint16_t input_pin);


/** @brief Read continuous conversion ADC channel.
 * @param[in] config IC configure parameters struct.
 * @param[out] adc_raw Pointer to store the ADC raw value.
 * @return HAL status code.
 */
HAL_StatusTypeDef TLA2024_read_adc_continuous(tla2024_congif_t *config, int16_t *adc_raw);


/** @brief Read one single-ended ADC channel.
 * @param[in] config IC configure parameters struct.
 * @param[in] input_pin ADC input pin number.
 * @param[out] adc_raw Pointer to store the ADC raw value.
 * @return HAL status code.
 */
HAL_StatusTypeDef TLA2024_read_adc_single_ended(tla2024_congif_t *config, uint16_t input_pin, int16_t *adc_raw);


/** @} */

#ifdef __cplusplus
}
#endif

#endif /* TLA2024_H */