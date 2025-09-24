//#include <zephyr/zephyr.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

// #define GPIO_PIN 15
// #define GPIO_PORT "GPIO_1"  // P1.15
// #define GPIO_PIN 3
// #define GPIO_PORT "GPIO_1"  // On nRF5340 DK, GPIO 13 is on port 0

#define INFERENCE_GPIO_NODE DT_ALIAS(gpioinferencepin)

static const struct gpio_dt_spec gpioinferencepin = GPIO_DT_SPEC_GET(INFERENCE_GPIO_NODE, gpios);

int main(void)
{
    int ret;

	if (!gpio_is_ready_dt(&gpioinferencepin)) {
		return 0;
	}
	ret = gpio_pin_configure_dt(&gpioinferencepin, GPIO_OUTPUT_ACTIVE);


	if (ret < 0) {
		return 0;
	}

    while (1) {
        // Set pin high for 1 second
        ret = gpio_pin_set_dt(&gpioinferencepin,1);
        k_sleep(K_SECONDS(1));

        // Set pin low for 2 seconds
        ret =  gpio_pin_set_dt(&gpioinferencepin,0);
        k_sleep(K_SECONDS(2));

    }

    return 0;
}
