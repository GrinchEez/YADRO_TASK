#include "rgbw_driver.h"

/** @brief RGBW controller register addresses. */
#define RGBW_REG_SHUTDOWN                (0x00U)
#define RGBW_REG_PWM_D1                  (0x05U)
#define RGBW_REG_PWM_D2                  (0x06U)
#define RGBW_REG_PWM_D3                  (0x07U)
#define RGBW_REG_PWM_D4                  (0x08U)
#define RGBW_REG_UPDATE                  (0x25U)
#define RGBW_REG_LED_CTRL_D1             (0x2AU)
#define RGBW_REG_LED_CTRL_D2             (0x2BU)
#define RGBW_REG_LED_CTRL_D3             (0x2CU)
#define RGBW_REG_LED_CTRL_D4             (0x2DU)
#define RGBW_REG_GLOBAL_CONTROL          (0x4AU)
#define RGBW_REG_OUTPUT_FREQUENCY        (0x4BU)
#define RGBW_REG_RESET                   (0x4FU)

/** @brief RGBW controller configuration values. */
#define RGBW_SHUTDOWN_NORMAL_MODE        (0x01U)
#define RGBW_GLOBAL_ENABLE               (0x00U)
#define RGBW_GLOBAL_DISABLE              (0x01U)
#define RGBW_PWM_FREQ_3KHZ               (0x00U)
#define RGBW_LED_STATE_MASK              (0x01U)
#define RGBW_LED_STATE_ON                (0x01U)
#define RGBW_LED_STATE_OFF               (0x00U)
#define RGBW_LED_CURRENT_IMAX            (0x00U)
#define RGBW_UPDATE_TRIGGER              (0x00U)
#define RGBW_RESET_TRIGGER               (0x00U)

/** @brief Internal buffer size for I2C transactions. */
#define RGBW_I2C_BUFFER_SIZE             (2U)

/**
 * @brief Converts I2C driver error status to RGBW driver error status.
 *
 * @param status    I2C driver error status.
 *
 * @return RGBW_Error_t Converted RGBW driver status.
 */
static RGBW_Error_t RGBW_ConvertI2CStatus(const I2C_Error_t status)
{
    if (status == I2C_ERR_SUCCESS)
    {
        return RGBW_OK;
    }

    return RGBW_ERR_I2C;
}

/**
 * @brief Writes a value to the specified RGBW controller register.
 *
 * @param handle     Pointer to initialized driver handle.
 * @param reg        Register address to write to.
 * @param value      Value to write into the register.
 *
 * @return RGBW_Error_t Status of the operation.
 */
static RGBW_Error_t RGBW_WriteRegister(RGBW_Handle_t* handle,
                                        const BYTE reg,
                                        const BYTE value)
{
    BYTE buffer[RGBW_I2C_BUFFER_SIZE];
    I2C_Error_t i2c_status;

    if (handle == NULL)
    {
        return RGBW_ERR_BAD_PARAM;
    }

    buffer[0] = reg;
    buffer[1] = value;

    i2c_status = I2C_Start(handle->i2c_channel,
                           handle->i2c_address,
                           I2C_DIR_WRITE);

    if (i2c_status != I2C_ERR_SUCCESS)
    {
        return RGBW_ConvertI2CStatus(i2c_status);
    }

    i2c_status = I2C_Write(handle->i2c_channel,
                           buffer,
                           RGBW_I2C_BUFFER_SIZE);

    if (i2c_status != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(handle->i2c_channel);
        return RGBW_ConvertI2CStatus(i2c_status);
    }

    i2c_status = I2C_Stop(handle->i2c_channel);

    if (i2c_status != I2C_ERR_SUCCESS)
    {
        return RGBW_ConvertI2CStatus(i2c_status);
    }

    return RGBW_OK;
}

/**
 * @brief Applies pending PWM and LED control register changes.
 *
 * @param handle     Pointer to initialized driver handle.
 *
 * @return RGBW_Error_t Status of the operation.
 */
static RGBW_Error_t RGBW_UpdateRegisters(RGBW_Handle_t* handle)
{
    return RGBW_WriteRegister(handle,
                              RGBW_REG_UPDATE,
                              RGBW_UPDATE_TRIGGER);
}

/**
 * @brief Gets the PWM register address for the specified channel.
 *
 * @param channel    LED channel index.
 *
 * @return BYTE Register address of the PWM register for the given channel.
 */
static BYTE RGBW_GetPWMRegister(const RGBW_Channel_t channel)
{
    static const BYTE pwm_registers[RGBW_CHANNEL_MAX] =
    {
        RGBW_REG_PWM_D1,
        RGBW_REG_PWM_D2,
        RGBW_REG_PWM_D3,
        RGBW_REG_PWM_D4
    };

    return pwm_registers[channel];
}

/**
 * @brief Gets the LED control register address for the specified channel.
 *
 * @param channel    LED channel index.
 *
 * @return BYTE Register address of the LED control register for the given channel.
 */
static BYTE RGBW_GetControlRegister(const RGBW_Channel_t channel)
{
    static const BYTE control_registers[RGBW_CHANNEL_MAX] =
    {
        RGBW_REG_LED_CTRL_D1,
        RGBW_REG_LED_CTRL_D2,
        RGBW_REG_LED_CTRL_D3,
        RGBW_REG_LED_CTRL_D4
    };

    return control_registers[channel];
}

/**
 * @brief Initializes the RGBW controller driver instance.
 *
 * @param handle        Pointer to driver handle structure to be initialized.
 * @param i2c_channel   I2C channel index to which the RGBW controller is connected.
 * @param i2c_address   7-bit I2C slave address of the RGBW controller.
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_Init(RGBW_Handle_t* handle,
                        const I2C_Ch_t i2c_channel,
                        const BYTE i2c_address)
{
    RGBW_Error_t status;

    if (handle == NULL)
    {
        return RGBW_ERR_BAD_PARAM;
    }

    handle->i2c_channel = i2c_channel;
    handle->i2c_address = i2c_address;

    if (I2C_Init(i2c_channel, I2C_FREQ_100_KHZ) != I2C_ERR_SUCCESS)
    {
        return RGBW_ERR_I2C;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_REG_RESET,
                                RGBW_RESET_TRIGGER);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_REG_SHUTDOWN,
                                RGBW_SHUTDOWN_NORMAL_MODE);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_REG_OUTPUT_FREQUENCY,
                                RGBW_PWM_FREQ_3KHZ);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_REG_GLOBAL_CONTROL,
                                RGBW_GLOBAL_DISABLE);

    if (status != RGBW_OK)
    {
        return status;
    }

    return RGBW_OK;
}

/**
 * @brief Sets the PWM brightness level for the specified LED channel.
 *
 * @param handle        Pointer to initialized driver handle.
 * @param channel       LED channel index.
 * @param brightness    PWM duty cycle value (0-255).
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetBrightness(RGBW_Handle_t* handle,
                                 const RGBW_Channel_t channel,
                                 const BYTE brightness)
{
    RGBW_Error_t status;

    if ((handle == NULL) ||
        (channel >= RGBW_CHANNEL_MAX))
    {
        return RGBW_ERR_BAD_PARAM;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_GetPWMRegister(channel),
                                brightness);

    if (status != RGBW_OK)
    {
        return status;
    }

    return RGBW_UpdateRegisters(handle);
}

/**
 * @brief Enables or disables the specified LED channel.
 *
 * @param handle        Pointer to initialized driver handle.
 * @param channel       LED channel index.
 * @param enabled       Channel state (true = enabled, false = disabled).
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetChannelState(RGBW_Handle_t* handle,
                                   const RGBW_Channel_t channel,
                                   const bool enabled)
{
    RGBW_Error_t status;
    BYTE reg_value;

    if ((handle == NULL) ||
        (channel >= RGBW_CHANNEL_MAX))
    {
        return RGBW_ERR_BAD_PARAM;
    }

    reg_value = RGBW_LED_CURRENT_IMAX;
    
    if (enabled)
    {
        reg_value |= RGBW_LED_STATE_ON;
    }

    status = RGBW_WriteRegister(handle,
                                RGBW_GetControlRegister(channel),
                                reg_value);

    if (status != RGBW_OK)
    {
        return status;
    }

    return RGBW_UpdateRegisters(handle);
}

/**
 * @brief Enables or disables all LED channels simultaneously (requirement 3.2).
 *
 * @param handle        Pointer to initialized driver handle.
 * @param enabled       State for all channels (true = enabled, false = disabled).
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetAllChannelsState(RGBW_Handle_t* handle, const bool enabled)
{
    RGBW_Error_t status;
    uint8_t i;
    BYTE reg_value;

    if (handle == NULL)
    {
        return RGBW_ERR_BAD_PARAM;
    }

    reg_value = RGBW_LED_CURRENT_IMAX;
    
    if (enabled)
    {
        reg_value |= RGBW_LED_STATE_ON;
    }

    for (i = 0U; i < RGBW_CHANNEL_MAX; i++)
    {
        status = RGBW_WriteRegister(handle,
                                    RGBW_GetControlRegister((RGBW_Channel_t)i),
                                    reg_value);
        if (status != RGBW_OK)
        {
            return status;
        }
    }

    return RGBW_UpdateRegisters(handle);
}

/**
 * @brief Sets the RGB color for the RGBW controller using channels D1, D2, D3.
 *
 * @param handle        Pointer to initialized driver handle.
 * @param color         Pointer to RGB color structure containing red, green, and blue values.
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetRGB(RGBW_Handle_t* handle,
                          const RGBW_Color_t* color)
{
    RGBW_Error_t status;

    if ((handle == NULL) ||
        (color == NULL))
    {
        return RGBW_ERR_BAD_PARAM;
    }

    status = RGBW_SetBrightness(handle,
                                RGBW_CHANNEL_D1,
                                color->red);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_SetBrightness(handle,
                                RGBW_CHANNEL_D2,
                                color->green);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_SetBrightness(handle,
                                RGBW_CHANNEL_D3,
                                color->blue);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_SetChannelState(handle,
                                  RGBW_CHANNEL_D1,
                                  true);

    if (status != RGBW_OK)
    {
        return status;
    }

    status = RGBW_SetChannelState(handle,
                                  RGBW_CHANNEL_D2,
                                  true);

    if (status != RGBW_OK)
    {
        return status;
    }

    return RGBW_SetChannelState(handle,
                                RGBW_CHANNEL_D3,
                                true);
}