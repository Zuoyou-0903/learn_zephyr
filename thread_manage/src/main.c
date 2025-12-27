#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define THREAD_PRIORITY 5

// 线程栈空间
K_THREAD_STACK_DEFINE(my_stack_area, STACK_SIZE);

// 线程函数
void my_thread_function(void *arg1, void *arg2, void *arg3)
{
    while (1)
    {
        printk("线程正在运行...\n");
        k_msleep(1000); // 休眠1秒
    }
}

// 线程控制块
struct k_thread my_thread_data;

int main(void)
{
    // 创建线程
    k_thread_create(&my_thread_data,
                    my_stack_area,
                    K_THREAD_STACK_SIZEOF(my_stack_area),
                    my_thread_function,
                    NULL, NULL, NULL,
                    THREAD_PRIORITY,
                    0, K_NO_WAIT);

    return 0;
}