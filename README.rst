Overview
********

The Blinky sample blinks an LED when button is pressed.
Button is implemented as custom device driver (need external module: ).

Adding board support
********************

To add support for your board, add something like this to your devicetree:

Overlay for nucleo L476rg

/ {
    aliases {
        blue-btn = &buttons_1;
    };

    custom-buttons {
        buttons_1: custom-buttons_1 {
            compatible = "custom,buttons";
            pin = <&B1>;
        };
    };
    
    gpio-keys {
        compatible = "gpio-keys";

        B1: gpioc13 {
            gpios = <&gpioc 13 (GPIO_ACTIVE_LOW | GPIO_PULL_UP)>;
        };
    };
};


Overlay for STM32F429i disc1

/ {
    aliases {
        blue-btn = &buttons_1;
    };

    custom-buttons {
        buttons_1: custom-buttons_1 {
            compatible = "custom,buttons";
            pin = <&B1>;
        };
    };
    
    gpio-keys {
        compatible = "gpio-keys";

        B1: gpioa0 {
            gpios = <&gpioa 0 (GPIO_ACTIVE_LOW | GPIO_PULL_UP)>;
        };
    };
};
