//List all GLOBAL variable/pins here as well as other function declarations that do not fit into the other categories.
#pragma once
#include "driver/gpio.h"
#include "driver/i2c_master.h"

//Pin Definitions
#define BME690_SDA_PIN GPIO_NUM_14
#define BME690_SCL_PIN GPIO_NUM_21
#define GENERAL_SDA_PIN GPIO_NUM_8
#define GENERAL_SCL_PIN GPIO_NUM_9

#define ONBOARD_LED_R_PIN GPIO_NUM_47
#define ONBOARD_LED_G_PIN GPIO_NUM_48
#define ONBOARD_LED_B_PIN GPIO_NUM_38

#define FAN_PWM_PIN GPIO_NUM_2

//Address Definitions
#define OLED__ADDR 0x3C
#define BME690_ADDR 0x76

//Color Code Definitions
#define RED_CODE 100, 0, 0
#define YELLOW_CODE 100, 100, 0
#define GREEN_CODE 0, 100, 0
#define ORANGE_CODE 100, 50, 0
#define PURPLE_CODE 100, 0, 100
#define DEEP_PURPLE_CODE 255, 0, 255

//extern for i2c
extern i2c_master_bus_handle_t bmeBusHandle;
extern i2c_master_dev_handle_t bmeDeviceHandle;

//Function Declarations  

void LED_init();

void LED_setColor(uint8_t R, uint8_t G, uint8_t B); //RGB values are 0-255 each. Sets Color of onboard RGB LED. 

bool initializeFanPWM();

void setFanSpeed(uint8_t speed); //Speed value is 0-255. Sets PWM driven fan speed. 0 = 0% speed, 255 = 100% speed.