//#include <zephyr/zephyr.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define GPIO_PIN 12
#define GPIO_PORT "GPIO_1"  // P0.13 is on GPIO_0
// #define GPIO_PIN 3
// #define GPIO_PORT "GPIO_1"  // On nRF5340 DK, GPIO 13 is on port 0

int main(void)
{
    const struct device *gpio_dev;
    int ret;

    gpio_dev = device_get_binding(GPIO_PORT);
    if (gpio_dev == NULL) {
        printk("Error: failed to bind to GPIO device %s\n", GPIO_PORT);
        return 0;
    }

    ret = gpio_pin_configure(gpio_dev, GPIO_PIN, GPIO_OUTPUT);
    if (ret != 0) {
        printk("Error %d: failed to configure pin %d\n", ret, GPIO_PIN);
        return 0;
    }

    while (1) {
        // Set pin high for 1 second
        gpio_pin_set(gpio_dev, GPIO_PIN, 1);
        k_sleep(K_SECONDS(1));

        // Set pin low for 2 seconds
        gpio_pin_set(gpio_dev, GPIO_PIN, 0);
        k_sleep(K_SECONDS(2));
    }

    return 0;
}
