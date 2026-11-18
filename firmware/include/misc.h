//List all GLOBAL variable/pins here as well as other function declarations that do not fit into the other categories.
#pragma once

//Pin Definitions
#define SDA_PIN 8
#define SCL_PIN 9
#define ONBOARD_LED_R_PIN 47
#define ONBOARD_LED_G_PIN 48
#define ONBOARD_LED_B_PIN 38
#define FAN_PWM_PIN 2

//Address Definitions
#define LCD__ADDR 0x78
#define BME690_ADDR 0x76

//Color Code Definitions
#define RED {255, 0, 0}
#define YELLOW {255, 255, 0}
#define GREEN {0, 255, 0}

//Function Declarations  
void LED_setColor(byte R, byte G, byte B); //RGB values are 0-255 each. Sets Color of onboard RGB LED. 

void LED_setColor(byte color[3]); //RGB values are 0-255 each. Sets Color of onboard RGB LED.

void setFanSpeed(byte speed); //Speed value is 0-255. Sets PWM driven fan speed. 0 = 0% speed, 255 = 100% speed.