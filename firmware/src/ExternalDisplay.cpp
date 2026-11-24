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
#include "SensorData.h"

#include "driver/i2c_master.h"
#include "esp_err.h"

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

constexpr gpio_num_t DISPLAY_SDA_PIN = GPIO_NUM_8;
constexpr gpio_num_t DISPLAY_SCL_PIN = GPIO_NUM_9;
constexpr i2c_port_num_t DISPLAY_I2C_PORT = I2C_NUM_1;

uint8_t displayAddress = 0x3C;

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

    result = i2c_master_probe(
        displayBus,
        0x3C,
        1000
    );

    if (result == ESP_OK) {
        displayAddress = 0x3C;
    } else {
        result = i2c_master_probe(
            displayBus,
            0x3D,
            1000
        );

        if (result == ESP_OK) {
            displayAddress = 0x3D;
        } else {
            printf("No OLED response at 0x3C or 0x3D\n");
            return false;
        }
    }

    printf(
        "OLED responded at address 0x%02X\n",
        displayAddress
    );


    i2c_device_config_t deviceConfig = {};

    deviceConfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    deviceConfig.device_address = displayAddress;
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
        displayAddress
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

static const uint8_t FONT_DIGITS[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}  // 9
};

static const uint8_t FONT_SPACE[5] = {
    0x00, 0x00, 0x00, 0x00, 0x00
};

static const uint8_t FONT_DOT[5] = {
    0x00, 0x00, 0x60, 0x00, 0x00
};

static const uint8_t FONT_COLON[5] = {
    0x00, 0x36, 0x36, 0x00, 0x00
};

static const uint8_t FONT_MINUS[5] = {
    0x08, 0x08, 0x08, 0x08, 0x00
};

static const uint8_t FONT_PERCENT[5] = {
    0x63, 0x13, 0x08, 0x64, 0x63
};

static const uint8_t FONT_T[5] = {
    0x01, 0x01, 0x7F, 0x01, 0x01
};

static const uint8_t FONT_H[5] = {
    0x7F, 0x08, 0x08, 0x08, 0x7F
};

static const uint8_t FONT_P[5] = {
    0x7F, 0x09, 0x09, 0x09, 0x06
};

static const uint8_t FONT_M[5] = {
    0x7F, 0x02, 0x0C, 0x02, 0x7F
};

static const uint8_t FONT_C[5] = {
    0x3E, 0x41, 0x41, 0x41, 0x22
};
static const uint8_t FONT_M_LOWER[5] = {
    0x7C, 0x04, 0x18, 0x04, 0x78
};

static const uint8_t FONT_G_LOWER[5] = {
    0x18, 0xA4, 0xA4, 0xA4, 0x7C
};
static const uint8_t* getCharacter(char character)
{
    if (character >= '0' && character <= '9') {
        return FONT_DIGITS[character - '0'];
    }

    if (character == ' ') {
        return FONT_SPACE;
    }

    if (character == '.') {
        return FONT_DOT;
    }

    if (character == ':') {
        return FONT_COLON;
    }

    if (character == '-') {
        return FONT_MINUS;
    }

    if (character == '%') {
        return FONT_PERCENT;
    }

    if (character == 'T') {
        return FONT_T;
    }

    if (character == 'H') {
        return FONT_H;
    }

    if (character == 'P') {
        return FONT_P;
    }

    if (character == 'M') {
        return FONT_M;
    }

    if (character == 'C') {
        return FONT_C;
    }
    if (character == 'm') {
    return FONT_M_LOWER;
    }
    if (character == 'g') {
        return FONT_G_LOWER;
    }
    return FONT_SPACE;
}

static void writeText(
    uint8_t* displayBuffer,
    uint8_t page,
    uint8_t column,
    const char* text
)
{
    while (*text != '\0' && column < 123) {
        const uint8_t* character =
            getCharacter(*text);

        for (uint8_t index = 0; index < 5; index++) {
            displayBuffer[
                page * 128 + column + index
            ] = character[index];
        }

        column += 6;
        text++;
    }
}

void displayShowReadings(
    const SensorData& bmeReadings,
    const SensorData& bmvReadings
)
{
    if (displayDevice == nullptr) {
        return;
    }

    uint8_t displayBuffer[128 * 8] = {};
    char line[24];

    snprintf(
        line,
        sizeof(line),
        "T:%.1fC",
        bmeReadings.temperature
    );
    writeText(displayBuffer, 1, 0, line);

    snprintf(
        line,
        sizeof(line),
        "H:%.1f%%",
        bmeReadings.humidity
    );
    writeText(displayBuffer, 2, 0, line);

    snprintf(
        line,
        sizeof(line),
        "P:%.2fmmHg",
        bmeReadings.pressure/133.3224f
    );
    writeText(displayBuffer, 3, 0, line);

    snprintf(
        line,
        sizeof(line),
        "PM1  :%.1f",
        bmvReadings.pm1
    );
    writeText(displayBuffer, 5, 0, line);

    snprintf(
        line,
        sizeof(line),
        "PM2.5:%.1f",
        bmvReadings.pm2_5
    );
    writeText(displayBuffer, 6, 0, line);

    snprintf(
        line,
        sizeof(line),
        "PM10 :%.1f",
        bmvReadings.pm10
    );
    writeText(displayBuffer, 7, 0, line);

    for (uint8_t page = 0; page < 8; page++) {
        sendCommand(0xB0 | page);
        sendCommand(0x00);
        sendCommand(0x10);

        sendData(
            &displayBuffer[page * 128],
            128
        );
    }
}