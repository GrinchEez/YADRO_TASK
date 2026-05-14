#ifndef RGBW_DRIVER_H
#define RGBW_DRIVER_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "i2c.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef uint8_t BYTE;

/** @brief Enumeration of RGBW driver status codes. */
typedef enum
{
    RGBW_OK                 = (0U),
    RGBW_ERR_BAD_PARAM      = (1U),
    RGBW_ERR_I2C            = (2U)
} RGBW_Error_t;

/** @brief Enumeration of RGBW LED channels. */
typedef enum
{
    RGBW_CHANNEL_D1         = (0U),
    RGBW_CHANNEL_D2         = (1U),
    RGBW_CHANNEL_D3         = (2U),
    RGBW_CHANNEL_D4         = (3U),
    RGBW_CHANNEL_MAX        = (4U)
} RGBW_Channel_t;

/** @brief RGB color container structure. */
typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} RGBW_Color_t;

/** @brief RGBW driver instance handle structure. */
typedef struct
{
    I2C_Ch_t    i2c_channel;
    BYTE        i2c_address;
} RGBW_Handle_t;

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
                        const BYTE i2c_address);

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
                                 const BYTE brightness);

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
                                   const bool enabled);

/**
 * @brief Enables or disables all LED channels simultaneously.
 *
 * @param handle        Pointer to initialized driver handle.
 * @param enabled       State for all channels (true = enabled, false = disabled).
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetAllChannelsState(RGBW_Handle_t* handle, const bool enabled);

/**
 * @brief Sets the RGB color for the RGBW controller using channels D1, D2, D3.
 *
 * @param handle        Pointer to initialized driver handle.
 * @param color         Pointer to RGB color structure containing red, green, and blue values.
 *
 * @return RGBW_Error_t Status of the operation.
 */
RGBW_Error_t RGBW_SetRGB(RGBW_Handle_t* handle,
                          const RGBW_Color_t* color);

#ifdef __cplusplus
}
#endif

#endif /* RGBW_DRIVER_H */