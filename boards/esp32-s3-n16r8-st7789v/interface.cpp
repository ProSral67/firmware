#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <Arduino.h>
#include <interface.h>

#ifndef SEL_BTN
#define SEL_BTN 17
#endif
#ifndef UP_BTN
#define UP_BTN 11
#endif
#ifndef DW_BTN
#define DW_BTN 8
#endif
#ifndef L_BTN
#define L_BTN 9
#endif
#ifndef R_BTN
#define R_BTN 10
#endif 
#ifndef ESC_BTN
#define ESC_BTN 14
#endif 


static DeviceButtons buttonsCfg() {
    return DeviceButtons{L_BTN, R_BTN, UP_BTN, DW_BTN, SEL_BTN};
}

void _setup_gpio() {
    bruceConfigPins.irTx = 12;
    bruceConfigPins.irRx = 13;
    bruceConfigPins.rfTx =-1;
    bruceConfigPins.rfRx = -1;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.i2c_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.uart_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.gps_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.outer_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.PN532_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.CC1101_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};

    // Пины NRF24L01: sck=38, miso=40, mosi=39, cs(ss)=47, ce=21
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)38, (gpio_num_t)40, (gpio_num_t)39, (gpio_num_t)47, (gpio_num_t)21
    };

    hal_buttons_init(buttonsCfg(), 5);
    bruceConfig.colorInverted = 0;
}

void _post_setup_gpio() {
    bruceConfigPins.irTx = 12;
    bruceConfigPins.irRx = 13;
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}


void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    static const int pins[6] = {SEL_BTN, UP_BTN, DW_BTN, L_BTN, R_BTN, 14};
    static uint32_t downSince[6] = {0};
    static bool fired[6] = {false};

    for (int i = 0; i < 6; i++) {
        gpio_pullup_en((gpio_num_t)pins[i]);
        if (digitalRead(pins[i]) == LOW) {
            if (!downSince[i]) downSince[i] = millis();
            else if (millis() - downSince[i] >= 40 && !fired[i]) {
                fired[i] = true;
                if (wakeUpScreen()) return;
                AnyKeyPress = true;
                if (i == 0) SelPress = true;
                if (i == 1) { UpPress = true; PrevPress = true; }
                if (i == 2) { DownPress = true; NextPress = true; }
                if (i == 3) { PrevPagePress = true; PrevPress = true; }
                if (i == 4) { NextPagePress = true; NextPress = true; }
                if (i == 5) EscPress = true;
            }
        } else {
            downSince[i] = 0;
            fired[i] = false;
        }
    }
}



void powerOff() {}

void checkReboot() {}

