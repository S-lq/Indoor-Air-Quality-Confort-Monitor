#include <Arduino.h>
#include <misc.h>

void LED_setColor(byte R, byte G, byte B) { 
    analogWrite(ONBOARD_LED_R_PIN, R);
    analogWrite(ONBOARD_LED_G_PIN, G);
    analogWrite(ONBOARD_LED_B_PIN, B);
}

void LED_setColor(byte color[3]) { //overloaded fnc to easily set color using an array of 3 bytes.
    analogWrite(ONBOARD_LED_R_PIN, color[0]);
    analogWrite(ONBOARD_LED_G_PIN, color[1]);
    analogWrite(ONBOARD_LED_B_PIN, color[2]);
}

