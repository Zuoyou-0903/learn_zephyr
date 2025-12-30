#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>

#include "bsp_ws2812b.h"

#define STRIP_NODE DT_CHOSEN(zephyr_led_strip)

static const struct device *strip = DEVICE_DT_GET(STRIP_NODE);
static struct led_rgb px[1];


void bsp_ws2812b_show_green(void)
{
    px[0] = (struct led_rgb){.r = 0x00, .g = 0x10, .b = 0x00};
    led_strip_update_rgb(strip, px, 1);
}

void bsp_ws2812b_show_blue(void)
{
    px[0] = (struct led_rgb){.r = 0x00, .g = 0x00, .b = 0x10};
    led_strip_update_rgb(strip, px, 1);
}

void bsp_ws2812b_show_red(void)
{
    px[0] = (struct led_rgb){.r = 0x10, .g = 0x00, .b = 0x00};
    led_strip_update_rgb(strip, px, 1);
}

void bsp_ws2812b_show_white(void)
{
    px[0] = (struct led_rgb){.r = 0x10, .g = 0x10, .b = 0x10};
    led_strip_update_rgb(strip, px, 1);
}