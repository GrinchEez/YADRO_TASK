#include <stdio.h>
#include <stdint.h>

#include "i2c.h"

/**
 * @brief Initializes the specified I2C channel with the given frequency.
 * @param i2c_ch    I2C channel index.
 * @param i2c_freq  I2C bus frequency configuration index.
 * @return I2C_Error_t Status of the operation.
 */
I2C_Error_t I2C_Init(const I2C_Ch_t i2c_ch,
                     const I2C_Freq_t i2c_freq)
{
    printf("[MOCK] I2C_Init: channel=%u, frequency=%u\n",
           (uint32_t)i2c_ch,
           (uint32_t)i2c_freq);

    return I2C_ERR_SUCCESS;
}

/**
 * @brief Generates a START condition and transmits the slave address.
 *
 * @param i2c_ch    I2C channel index.
 * @param i2c_addr  7-bit I2C slave address.
 * @param direction Transfer direction (Read or Write).
 *
 * @return I2C_Error_t Status of the operation.
 */
I2C_Error_t I2C_Start(const I2C_Ch_t i2c_ch,
                      const BYTE i2c_addr,
                      const I2C_Dir_t direction)
{
    printf("[MOCK] I2C_Start: channel=%u, addr=0x%02X, dir=%u\n",
           (uint32_t)i2c_ch,
           i2c_addr,
           (uint32_t)direction);

    return I2C_ERR_SUCCESS;
}

/**
 * @brief Generates a STOP condition to terminate the current transaction.
 *
 * @param i2c_ch    I2C channel index.
 *
 * @return I2C_Error_t Status of the operation.
 */
I2C_Error_t I2C_Stop(const I2C_Ch_t i2c_ch)
{
    printf("[MOCK] I2C_Stop: channel=%u\n",
           (uint32_t)i2c_ch);

    return I2C_ERR_SUCCESS;
}

/**
 * @brief Reads data from the I2C slave device.
 *
 * @param i2c_ch        I2C channel index.
 * @param data_bytes    Pointer to buffer where received data will be stored.
 * @param length        Number of bytes to read (must be > 0).
 *
 * @return I2C_Error_t Status of the operation.
 */
I2C_Error_t I2C_Read(const I2C_Ch_t i2c_ch,
                     BYTE* const data_bytes,
                     const uint16_t length)
{
    if ((data_bytes == NULL) || (length == 0U))
    {
        return I2C_ERR_BAD_PARAMS;
    }

    printf("[MOCK] I2C_Read: channel=%u, length=%u\n",
           (uint32_t)i2c_ch,
           (uint32_t)length);
           
    for (uint16_t i = 0U; i < length; i++)
    {
        data_bytes[i] = 0x00U;
    }

    return I2C_ERR_SUCCESS;
}

/**
 * @brief Writes data to the I2C slave device.
 *
 * @param i2c_ch        I2C channel index.
 * @param data_bytes    Pointer to buffer containing data to send.
 * @param length        Number of bytes to write (must be > 0).
 *
 * @return I2C_Error_t Status of the operation.
 */
I2C_Error_t I2C_Write(const I2C_Ch_t i2c_ch,
                      const BYTE* const data_bytes,
                      const uint16_t length)
{
    if ((data_bytes == NULL) || (length == 0U))
    {
        return I2C_ERR_BAD_PARAMS;
    }

    if (length >= 2U)
    {
        printf("[MOCK] I2C_Write: channel=%u, reg=0x%02X, val=0x%02X, len=%u\n",
               (uint32_t)i2c_ch,
               data_bytes[0],
               data_bytes[1],
               (uint32_t)length);
    }
    else
    {
        printf("[MOCK] I2C_Write: channel=%u, len=%u\n",
               (uint32_t)i2c_ch,
               (uint32_t)length);
    }

    return I2C_ERR_SUCCESS;
}