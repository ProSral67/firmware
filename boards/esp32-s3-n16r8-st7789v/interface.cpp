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
#define UP_BTN 18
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
    bruceConfigPins.rfTx = -1;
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
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    static uint32_t t = 0;
    static bool escHeld = false;
    if (millis() - t < 40) return;
    t = millis();

    int pins[] = {SEL_BTN, UP_BTN, DW_BTN, L_BTN, R_BTN, 14};
    for (int p : pins) gpio_pullup_en((gpio_num_t)p);

    bool escNow = !digitalRead(14);
    if (escNow && !escHeld) EscPress = AnyKeyPress = true;
    escHeld = escNow;

    hal_buttons_poll_5(buttonsCfg());
}


void powerOff() {}

void checkReboot() {}

