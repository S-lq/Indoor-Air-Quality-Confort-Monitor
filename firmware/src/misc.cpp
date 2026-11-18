#include "misc.h"
#include "driver/ledc.h"
#include "esp_err.h"

/*********************************************************************************************
 * LED SETUP
 ********************************************************************************************/
#define LED_MODE LEDC_LOW_SPEED_MODE
#define LED_TIMER LEDC_TIMER_0
#define LED_FREQUENCY 5000
#define LED_RESOLUTION LEDC_TIMER_13_BIT

#define LED_RED_CHANNEL LEDC_CHANNEL_0
#define LED_GREEN_CHANNEL LEDC_CHANNEL_1
#define LED_BLUE_CHANNEL LEDC_CHANNEL_2

static constexpr uint32_t MAX_LED_DUTY =
    (1U << LED_RESOLUTION) - 1;


i2c_master_bus_handle_t bmeBusHandle = nullptr;
i2c_master_dev_handle_t bmeDeviceHandle = nullptr;

void LED_init(){  //LED initialization; iwithin arduino AnalogWrite hides all of this; 
    ledc_timer_config_t timerConfig = {};

    timerConfig.speed_mode = LED_MODE;
    timerConfig.timer_num = LED_TIMER;
    timerConfig.duty_resolution = LED_RESOLUTION;
    timerConfig.freq_hz = LED_FREQUENCY;
    timerConfig.clk_cfg = LEDC_AUTO_CLK;

    ledc_timer_config(&timerConfig);

    ledc_channel_config_t redChannel = {};
    redChannel.speed_mode = LED_MODE;
    redChannel.channel = LED_RED_CHANNEL;
    redChannel.timer_sel = LED_TIMER;
    redChannel.gpio_num = ONBOARD_LED_R_PIN;
    redChannel.duty = 0;
    redChannel.hpoint = 0;

    ledc_channel_config(&redChannel);

    ledc_channel_config_t greenChannel = {};
    greenChannel.speed_mode = LED_MODE;
    greenChannel.channel = LED_GREEN_CHANNEL;
    greenChannel.timer_sel = LED_TIMER;
    greenChannel.gpio_num = ONBOARD_LED_G_PIN;
    greenChannel.duty = 0;
    greenChannel.hpoint = 0;

    ledc_channel_config(&greenChannel);

    ledc_channel_config_t blueChannel = {};
    blueChannel.speed_mode = LED_MODE;
    blueChannel.channel = LED_BLUE_CHANNEL;
    blueChannel.timer_sel = LED_TIMER;
    blueChannel.gpio_num = ONBOARD_LED_B_PIN;
    blueChannel.duty = 0;
    blueChannel.hpoint = 0;

    ledc_channel_config(&blueChannel);
}

static uint32_t colorToDuty(uint8_t colorValue) { //Converts the duty cycle to 0-255 values
    return (static_cast<uint32_t>(colorValue) * MAX_LED_DUTY) / 255;
}

static void setLEDChannel( //Sets Single LED channel
    ledc_channel_t channel,
    uint8_t colorValue
) {
    uint32_t duty = colorToDuty(colorValue);

    ledc_set_duty(
        LED_MODE,
        channel,
        duty
    );

    ledc_update_duty(
        LED_MODE,
        channel
    );
}

void LED_setColor(uint8_t R, uint8_t G, uint8_t B) { 
    setLEDChannel(LED_RED_CHANNEL, R);
    setLEDChannel(LED_GREEN_CHANNEL, G);
    setLEDChannel(LED_BLUE_CHANNEL, B);
}


/*********************************************************************************************
 * Air Quality Conversion to Color (PM2.5) ug/m^3
 ********************************************************************************************/
//0-12 Green -> Good
//12-34.4 Yellow -> Moderate
//35.5-55.4 Orange
//Red
//Purple
//flashing Red and purple
/*********************************************************************************************
 *  SETUP
 ********************************************************************************************/