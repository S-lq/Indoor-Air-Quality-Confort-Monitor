/**
 * SSD1306 OLED display driver
 *
 * OLED connections:
 * SDA  -> GPIO 8
 * SCL  -> GPIO 9
 * VCC  -> 3.3 V
 * GND  -> GND
 *
 * 7-bit I2C address: 0x3C
 */

#include "ExternalDisplay.h"

#include "driver/i2c_master.h"
#include "esp_err.h"

#include <cstdio>
#include <cstddef>
#include <cstdint>

namespace {

constexpr gpio_num_t DISPLAY_SDA_PIN = GPIO_NUM_8;
constexpr gpio_num_t DISPLAY_SCL_PIN = GPIO_NUM_9;

constexpr i2c_port_num_t DISPLAY_I2C_PORT = I2C_NUM_1;
constexpr uint8_t DISPLAY_ADDRESS = 0x3C;

i2c_master_bus_handle_t displayBus = nullptr;
i2c_master_dev_handle_t displayDevice = nullptr;

} // namespace

static bool sendCommand(uint8_t command)
{
    if (displayDevice == nullptr) {
        return false;
    }

    // 0x00 tells the SSD1306 that the following byte is a command.
    uint8_t commandBuffer[2] = {
        0x00,
        command
    };

    esp_err_t result = i2c_master_transmit(
        displayDevice,
        commandBuffer,
        sizeof(commandBuffer),
        1000
    );

    if (result != ESP_OK) {
        printf(
            "OLED command 0x%02X failed: %s\n",
            command,
            esp_err_to_name(result)
        );
        return false;
    }

    return true;
}

static bool sendData(
    const uint8_t* data,
    size_t length
)
{
    if (displayDevice == nullptr || data == nullptr || length > 128) {
        return false;
    }

    // 0x40 tells the SSD1306 that the following bytes are display data.
    uint8_t buffer[129] = {};
    buffer[0] = 0x40;

    for (size_t index = 0; index < length; index++) {
        buffer[index + 1] = data[index];
    }

    return i2c_master_transmit(
        displayDevice,
        buffer,
        length + 1,
        1000
    ) == ESP_OK;
}

bool displayInit()
{
    // Prevent creating the same I2C device more than once.
    if (displayDevice != nullptr) {
        return true;
    }

    i2c_master_bus_config_t busConfig = {};

    busConfig.clk_source = I2C_CLK_SRC_DEFAULT;
    busConfig.i2c_port = DISPLAY_I2C_PORT;
    busConfig.sda_io_num = DISPLAY_SDA_PIN;
    busConfig.scl_io_num = DISPLAY_SCL_PIN;
    busConfig.glitch_ignore_cnt = 7;
    busConfig.flags.enable_internal_pullup = true;

    esp_err_t result = i2c_new_master_bus(
        &busConfig,
        &displayBus
    );

    if (result != ESP_OK) {
        printf(
            "OLED I2C bus creation failed: %s\n",
            esp_err_to_name(result)
        );
        return false;
    }

    result = i2c_master_probe(
        displayBus,
        DISPLAY_ADDRESS,
        1000
    );

    if (result != ESP_OK) {
        printf(
            "No OLED response at 0x%02X: %s\n",
            DISPLAY_ADDRESS,
            esp_err_to_name(result)
        );

        result = i2c_master_probe(
            displayBus,
            0x3D,
            1000
        );

        if (result == ESP_OK) {
            printf("OLED responded at 0x3D\n");
        } else {
            printf("No OLED response at 0x3C or 0x3D\n");
            return false;
        }
    }


    i2c_device_config_t deviceConfig = {};

    deviceConfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    deviceConfig.device_address = DISPLAY_ADDRESS;
    deviceConfig.scl_speed_hz = 400000;

    result = i2c_master_bus_add_device(
        displayBus,
        &deviceConfig,
        &displayDevice
    );

    if (result != ESP_OK) {
        printf(
            "OLED device setup failed: %s\n",
            esp_err_to_name(result)
        );
        return false;
    }

    // SSD1306 initialization for a 128x64 display.
    const uint8_t initializationCommands[] = {
        0xAE,       // Display off

        0xD5, 0x80, // Clock divider
        0xA8, 0x3F, // Multiplex ratio: 64 rows
        0xD3, 0x00, // Display offset
        0x40,       // Start line

        0x8D, 0x14, // Enable charge pump
        0x20, 0x00, // Horizontal addressing mode

        0xA1,       // Segment remap
        0xC8,       // COM scan direction

        0xDA, 0x12, // COM pins for 128x64
        0x81, 0xCF, // Contrast
        0xD9, 0xF1, // Pre-charge
        0xDB, 0x40, // VCOMH

        0xA4,       // Resume RAM display
        0xA6,       // Normal display
        0xAF        // Display on
    };

    /*
     * Send each command separately.
     * This matches the working Polverine project.
     */
    for (size_t index = 0;
         index < sizeof(initializationCommands);
         index++) {

        if (!sendCommand(initializationCommands[index])) {
            printf(
                "OLED initialization failed at command 0x%02X\n",
                initializationCommands[index]
            );
            return false;
        }
    }

    printf(
        "OLED initialized at address 0x%02X on GPIO8/GPIO9\n",
        DISPLAY_ADDRESS
    );

    return true;
}

void displayClear()
{
    if (displayDevice == nullptr) {
        return;
    }

    uint8_t blankPage[128] = {};

    for (uint8_t page = 0; page < 8; page++) {
        sendCommand(0xB0 | page); // Select page
        sendCommand(0x00);        // Lower column address
        sendCommand(0x10);        // Upper column address
        sendData(blankPage, sizeof(blankPage));
    }
}

void displayTest()
{
    if (displayDevice == nullptr) {
        return;
    }

    uint8_t testPattern[128] = {};

    for (uint8_t index = 0; index < 128; index++) {
        testPattern[index] =
            (index % 2 == 0) ? 0xAA : 0x55;
    }

    for (uint8_t page = 0; page < 8; page++) {
        sendCommand(0xB0 | page); // Select page
        sendCommand(0x00);        // Lower column address
        sendCommand(0x10);        // Upper column address
        sendData(testPattern, sizeof(testPattern));
    }

    printf("OLED test pattern sent\n");
}