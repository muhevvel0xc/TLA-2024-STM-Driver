/* -------------------------------------------------------------------------- */
/*  tla2024.c — TLA2024 ADC driver                                            */
/*  Author: Metehan Kemal KAYAALP                                             */
/*  Date: 03.11.2026                                                          */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*  Includes                                                                  */
/* -------------------------------------------------------------------------- */
#include "tla2024.h"


/* -------------------------------------------------------------------------- */
/*  Static Functions Prototypes                                               */
/* -------------------------------------------------------------------------- */
static HAL_StatusTypeDef tla2024_write_register(tla2024_congif_t *config, const uint8_t reg, uint16_t value);
static HAL_StatusTypeDef tla2024_read_register(tla2024_congif_t *config, uint8_t reg, uint16_t *value);
static uint32_t calculate_timeout_cycle(uint32_t conversion_delay);
static HAL_StatusTypeDef tla2024_wait_conversion(tla2024_congif_t *config, const uint32_t timeout_cycles);
static void tla2024_dwt_init(void);


/* -------------------------------------------------------------------------- */
/*  Functions Definition                                                      */
/* -------------------------------------------------------------------------- */

/**
 * @brief Writes a 16-bit value to a TLA2024 register.
 *
 * @param[in] config TLA2024 configuration containing the I2C handle and address.
 * @param[in] reg Register pointer to write to.
 * @param[in] value 16-bit value to write.
 * @return HAL status of the I2C transmit operation, or HAL_ERROR if the
 *         configuration or I2C handle is NULL.
 */
static HAL_StatusTypeDef tla2024_write_register(tla2024_congif_t *config, const uint8_t reg, uint16_t value) {

    if (config == NULL || config->hi2c == NULL) {

        return HAL_ERROR;
    }

	uint8_t pData[3] = { 
        reg, 
        (uint8_t) (value >> 8),
        (uint8_t) (value & 0xFF) 
    };

	return (HAL_I2C_Master_Transmit(
        config->hi2c,
        TLA2024_I2C_HAL_ADDRESS(config->i2c_address),
        pData,
        sizeof(pData),
        TLA2024_I2C_TIMEOUT)
    );
}


/**
 * @brief Reads a 16-bit value from a TLA2024 register.
 *
 * @param[in] config TLA2024 configuration containing the I2C handle and address.
 * @param[in] reg Register pointer to read from.
 * @param[out] value Receives the 16-bit value read from the register.
 * @return HAL status of the I2C operation, or HAL_ERROR if an argument or the
 *         I2C handle is NULL.
 */
static HAL_StatusTypeDef tla2024_read_register(tla2024_congif_t *config, uint8_t reg, uint16_t *value) {

    if (config == NULL || config->hi2c == NULL || value == NULL) {

        return HAL_ERROR;
    }

    uint8_t pData[sizeof(uint16_t)] = { 0, 0 };

	HAL_StatusTypeDef status =  HAL_I2C_Master_Transmit(
        config->hi2c,
        TLA2024_I2C_HAL_ADDRESS(config->i2c_address),
        &reg,
        sizeof(reg),
        TLA2024_I2C_TIMEOUT
    );

    if(status != HAL_OK) {

        return status;
    }

	status = HAL_I2C_Master_Receive(
        config->hi2c,
        TLA2024_I2C_HAL_ADDRESS(config->i2c_address),
        pData,
        sizeof(pData),
        TLA2024_I2C_TIMEOUT
    );

    if (status != HAL_OK) {

        return status;
    }

	*value = ((pData[0] << 8) | pData[1]);
    
	return HAL_OK;
}



static uint32_t calculate_timeout_cycle(uint32_t conversion_delay){

    const uint32_t timeout_cycles = 
        (uint32_t)(((uint64_t)SystemCoreClock * conversion_delay)
        / SECOND_TO_MICROSECOND);

    return(timeout_cycles);
}

/**
 * @brief Initializes the DWT (Data Watchpoint and Trace)
 *        unit for ADC conversion tracking.
 * @return void
 */
static void tla2024_dwt_init(void) {

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    __DSB();    // wait for all memory accesses to complete for synchronization
    __ISB();    // flush the pipeline to ensure all instructions are completed before continuing
}



/**
 * @brief Waits for the TLA2024 ADC conversion to complete.
 *
 * @param[in] config TLA2024 configuration containing the I2C handle and address.
 * @return HAL status of the I2C operation, or HAL_ERROR if an argument or the
 *         I2C handle is NULL.
 */
static HAL_StatusTypeDef tla2024_wait_conversion(tla2024_congif_t *config, const uint32_t timeout_cycles){

    uint32_t start_cycles = DWT->CYCCNT;
    uint16_t config_status = 0;

    while ((uint32_t)(DWT->CYCCNT - start_cycles) <= timeout_cycles) {

        HAL_StatusTypeDef status = tla2024_read_register(
            config,
            TLA2024_REG_POINTER_CONFIG,
            &config_status
        );

        if (status != HAL_OK) {

            return status;
        }

        if ((config_status & TLA2024_REG_CONFIG_OS_MASK) ==
            TLA2024_REG_CONFIG_OS_NOTBUSY) {

            return HAL_OK;
        }
    }

    return HAL_TIMEOUT;
}



HAL_StatusTypeDef TLA2024_init(tla2024_congif_t* config){

    if (config == NULL || config->hi2c == NULL) {

        return HAL_ERROR;
    }

    tla2024_dwt_init();
    
    return(HAL_I2C_IsDeviceReady(
        config->hi2c,
        TLA2024_I2C_HAL_ADDRESS(config->i2c_address),
        TLA2024_INIT_TRIALS,
        TLA2024_I2C_TIMEOUT
        )
    );
}



HAL_StatusTypeDef TLA2024_read_adc_single_ended(tla2024_congif_t *config, uint16_t input_pin, int16_t *adc_raw) {

    if (config == NULL || config->hi2c == NULL || adc_raw == NULL) {

        return HAL_ERROR;
    }

    /* Check the input selection. */
    if ((input_pin &~ TLA2024_REG_CONFIG_MUX_MASK) != 0U) {

        return HAL_ERROR;
    }

    const uint32_t timeout_cycles = calculate_timeout_cycle(
        config->conversion_delay +
        TLA2024_CONVERSION_TIMEOUT_MARGE_US
    );

    const uint32_t mode_switch_cycles =
        calculate_timeout_cycle(TLA2024_MODE_SWITCH_TIMEOUT_US);

    if (timeout_cycles == 0U || mode_switch_cycles == 0U) {

        return HAL_ERROR;
    }

    const uint16_t register_config =
        TLA2024_REG_CONFIG_RESERVED_VALUE |
        config->data_rate                 |
        TLA2024_REG_CONFIG_MODE_SINGLE    |
        config->gain                      |
        input_pin                         |
        TLA2024_REG_CONFIG_OS_SINGLE;

    /* Select single-shot mode without triggering a new conversion. */
    const uint16_t stop_config =
        register_config & ~TLA2024_REG_CONFIG_OS_MASK;

    HAL_StatusTypeDef status = tla2024_write_register(
        config,
        TLA2024_REG_POINTER_CONFIG,
        stop_config
    );

    if (status != HAL_OK) {

        return status;
    }

    /* Wait for any previous conversion to finish. */
    status = tla2024_wait_conversion(
        config,
        mode_switch_cycles
    );

    if (status != HAL_OK) {

        return status;
    }

    /* Start a new conversion with the requested settings. */
    status = tla2024_write_register(
        config,
        TLA2024_REG_POINTER_CONFIG,
        register_config
    );

    if (status != HAL_OK) {

        return status;
    }

    status = tla2024_wait_conversion(
        config,
        timeout_cycles
    );

    if (status != HAL_OK) {

        return status;
    }

    uint16_t register_value = 0;

    status = tla2024_read_register(
        config,
        TLA2024_REG_POINTER_CONVERT,
        &register_value
    );

    if (status != HAL_OK) {

        return status;
    }

    /* Interpret the signed result before shifting. */
    *adc_raw =
        ((int16_t)register_value) >> TLA2024_SHIFT_REGISTER_CONSTANT;

    return HAL_OK;
}



HAL_StatusTypeDef TLA2024_start_continuous(tla2024_congif_t *config, uint16_t input_pin) {

    if (config == NULL || config->hi2c == NULL) {

        return HAL_ERROR;
    }

    /* Check the input pin */
    if ((input_pin &~ TLA2024_REG_CONFIG_MUX_MASK) != 0U) {

        return HAL_ERROR;
    }

    const uint32_t timeout_cycles = 
        (uint32_t)(((uint64_t)SystemCoreClock * config->conversion_delay * 2U)
        / SECOND_TO_MICROSECOND);

    if (timeout_cycles == 0U) {

        return HAL_ERROR;
    }

    const uint16_t register_config =
        TLA2024_REG_CONFIG_RESERVED_VALUE |
        config->data_rate                 |
        TLA2024_REG_CONFIG_MODE_CONTIN    |
        config->gain                      |
        input_pin;

    HAL_StatusTypeDef status = tla2024_write_register(
        config,
        TLA2024_REG_POINTER_CONFIG,
        register_config
    );

    if (status != HAL_OK) {

        return status;
    }

    const uint32_t start_tick = DWT->CYCCNT;
    while ((uint32_t)(DWT->CYCCNT - start_tick) <= timeout_cycles) {

        __NOP();
    }

    return HAL_OK;
}



HAL_StatusTypeDef TLA2024_read_adc_continuous(tla2024_congif_t *config, int16_t *adc_raw) {

    if (config == NULL || config->hi2c == NULL || adc_raw == NULL) {

        return HAL_ERROR;
    }

    uint16_t register_value = 0;

    HAL_StatusTypeDef status = tla2024_read_register(
        config,
        TLA2024_REG_POINTER_CONVERT,
        &register_value
    );

    if (status != HAL_OK) {

        return status;
    }

    *adc_raw = ((int16_t)register_value) >> (TLA2024_SHIFT_REGISTER_CONSTANT);

    return HAL_OK;
}