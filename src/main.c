#include "rgbw_driver.h"

#define RGBW_I2C_ADDRESS    (0x3CU)

int main(void)
{
    RGBW_Handle_t rgbw;
    RGBW_Color_t color =
    {
        .red = 255U,
        .green = 128U,
        .blue = 64U
    };

    //1.1, 1.2
    RGBW_Init(&rgbw, I2C_CH0, RGBW_I2C_ADDRESS);

    //2.1
    RGBW_SetBrightness(&rgbw, RGBW_CHANNEL_D1, 128U);
    RGBW_SetBrightness(&rgbw, RGBW_CHANNEL_D2, 64U);
    RGBW_SetBrightness(&rgbw, RGBW_CHANNEL_D3, 192U);
    RGBW_SetBrightness(&rgbw, RGBW_CHANNEL_D4, 255U);

    //3.1
    RGBW_SetChannelState(&rgbw, RGBW_CHANNEL_D1, true);
    RGBW_SetChannelState(&rgbw, RGBW_CHANNEL_D2, true);
    RGBW_SetChannelState(&rgbw, RGBW_CHANNEL_D3, true);
    RGBW_SetChannelState(&rgbw, RGBW_CHANNEL_D4, true);

    //3.2
    RGBW_SetAllChannelsState(&rgbw, false);
    RGBW_SetAllChannelsState(&rgbw, true);

    //4
    RGBW_SetRGB(&rgbw, &color);

    return 0;
}