#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "bsp_ws2812b.h"

int main(void)
{
    printk("start\n");
    // int ret = bsp_led_init();
    // if (ret)
    // {
    //     printk("LED init failed: %d\n", ret);
    //     return ret;
    // }
    if(!bsp_ws2812b_spi_init()){
        return -1;
    }

    while (1)
    {
        printk("showing\n");
        bsp_ws2812b_show_green();
        k_msleep(1000);
        bsp_ws2812b_show_red();
        k_msleep(1000);
        bsp_ws2812b_show_blue();
        k_msleep(1000);
        bsp_ws2812b_show_white();
        k_msleep(2000);
    }
}
