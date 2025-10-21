/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#ifdef CONFIG_CUSTOM_BUTTONS
#include <buttons.h>
#endif

#define SLEEP_TIME_MS   5000
#define BTN_DBC_TIME_MS   50

#define LED0_NODE 		DT_ALIAS(led0)
#define BUTTON0_NODE 	DT_ALIAS(blue_btn)

#if !DT_NODE_HAS_STATUS(LED0_NODE, okay)
#error "LED0 is not defined in the device tree"
#endif

#if !DT_NODE_HAS_STATUS(BUTTON0_NODE, okay)
#error "BUTTON0 (alias blue_btn) is not defined in the device tree"
#endif

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct device *button_dev = DEVICE_DT_GET(BUTTON0_NODE);

int main(void)
{
	int ret;
	bool led_state = true;
	uint8_t btn_state = 0;

    if (!gpio_is_ready_dt(&led) || !device_is_ready(button_dev)) {
		printf("Error: LED or Button device not ready\n");
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

    const struct buttons_api *btn_api = (const struct buttons_api *)button_dev->api;

	while (1) {

		ret = btn_api->get_state((const struct device *)button_dev, &btn_state);
		if (ret < 0) {
			printf("Error reading button state\n");
			continue;
		}
		
		if (btn_state) 
		{
			ret = gpio_pin_set_dt(&led, 1);
			if (ret < 0) {
				printf("Error toggling LED state\n");
				return 0;
			}
			
			printf("LED state: \"ON\"\n");
			k_msleep(BTN_DBC_TIME_MS);
		}
		else
		{
			ret = gpio_pin_set_dt(&led, 0);
			if (ret < 0) {
				printf("Error toggling LED state\n");
				return 0;
			}
			
			printf("LED state: \"OFF\"\n");
			k_msleep(SLEEP_TIME_MS);
		}

	}
	return 0;
}
