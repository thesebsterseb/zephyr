#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

/* GPIO pins on nRF52840 DK */
#define GPIO_NODE DT_NODELABEL(gpio0)
#define OUTPUT_PIN 2    // P0.02 - output pin
#define INPUT_PIN 3     // P0.03 - input pin

int main(void)
{
    const struct device *gpio_dev;
    int ret;
    int pin_state = 0;

    /* Get the GPIO device */
    gpio_dev = DEVICE_DT_GET(GPIO_NODE);
    if (!device_is_ready(gpio_dev)) {
        printk("GPIO device not ready\n");
        return -1;
    }

    /* Configure P0.02 as output */
    ret = gpio_pin_configure(gpio_dev, OUTPUT_PIN, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        printk("Error configuring output pin: %d\n", ret);
        return ret;
    }

    /* Configure P0.03 as input with pull-down resistor */
    ret = gpio_pin_configure(gpio_dev, INPUT_PIN, GPIO_INPUT | GPIO_PULL_DOWN);
    if (ret < 0) {
        printk("Error configuring input pin: %d\n", ret);
        return ret;
    }

    printk("GPIO communication started\n");
    printk("Connect P0.02 (output) to P0.03 (input) with a jumper wire\n");
    printk("Output Pin: P0.02, Input Pin: P0.03\n");

    while (1) {
        /* Toggle the output pin */
        pin_state = !pin_state;
        ret = gpio_pin_set(gpio_dev, OUTPUT_PIN, pin_state);
        if (ret < 0) {
            printk("Error setting output pin: %d\n", ret);
            return ret;
        }

        /* Read the input pin */
        int input_value = gpio_pin_get(gpio_dev, INPUT_PIN);
        if (input_value < 0) {
            printk("Error reading input pin: %d\n", input_value);
            return input_value;
        }

        /* Print the state */
        printk("Output: %s, Input: %s\n", 
               pin_state ? "HIGH" : "LOW",
               input_value ? "HIGH" : "LOW");

        /* Wait 1 second before next toggle */
        k_sleep(K_SECONDS(1));
    }

    return 0;
}