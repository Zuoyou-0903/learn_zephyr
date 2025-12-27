#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>

uint8_t t;

int main(void)
{
    printk("Hello Zephyr, my own application!\n");

    while (1)
    {
        LOG_INF("hello world\n");
        k_sleep(K_SECONDS(1));
    }

    return 0;
}
