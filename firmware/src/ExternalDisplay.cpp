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

volatile int g_fan_speed_percent = 0;

namespace {

constexpr gpio_num_t DISPLAY_SDA_PIN = GPIO_NUM_8;
constexpr gpio_num_t DISPLAY_SCL_PIN = GPIO_NUM_9;
constexpr i2c_port_num_t DISPLAY_I2C_PORT = I2C_NUM_1;

uint8_t displayAddress = 0x3C;

i2c_master_bus_handle_t displayBus = nullptr;
i2c_master_dev_handle_t displayDevice = nullptr;

}

static bool sendCommand(uint8_t command)
{
    if (displayDevice == nullptr) {
        return false;
    }

    uint8_t commandBuffer[2] = {
        0x00,
        command
    };

    return i2c_master_transmit(
        displayDevice,
        commandBuffer,
        sizeof(commandBuffer),
        1000
    ) == ESP_OK;
}

static bool sendData(
    const uint8_t* data,
    size_t length
)
{
    if (
        displayDevice == nullptr ||
        data == nullptr ||
        length > 128
    ) {
        return false;
    }

    uint8_t buffer[129] = {};
    buffer[0] = 0x40;

    for (size_t i = 0; i < length; i++) {
        buffer[i + 1] = data[i];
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
            "OLED I2C bus failed: %s\n",
            esp_err_to_name(result)
        );
        return false;
    }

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
            printf("OLED not found at 0x3C or 0x3D\n");
            return false;
        }
    }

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

    const uint8_t initializationCommands[] = {
        0xAE,

        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,

        0x8D, 0x14,
        0x20, 0x00,

        0xA1,
        0xC8,

        0xDA, 0x12,
        0x81, 0xCF,
        0xD9, 0xF1,
        0xDB, 0x40,

        0xA4,
        0xA6,
        0xAF
    };

    for (
        size_t i = 0;
        i < sizeof(initializationCommands);
        i++
    ) {
        if (!sendCommand(initializationCommands[i])) {
            printf(
                "OLED initialization failed at command 0x%02X\n",
                initializationCommands[i]
            );
            return false;
        }
    }

    printf(
        "OLED initialized at address 0x%02X "
        "using SDA GPIO8 and SCL GPIO9\n",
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
        sendCommand(0xB0 | page);
        sendCommand(0x00);
        sendCommand(0x10);
        sendData(blankPage, sizeof(blankPage));
    }
}

void displayTest()
{
    if (displayDevice == nullptr) {
        return;
    }

    uint8_t testPattern[128] = {};

    for (uint8_t i = 0; i < 128; i++) {
        testPattern[i] =
            (i % 2 == 0) ? 0xAA : 0x55;
    }

    for (uint8_t page = 0; page < 8; page++) {
        sendCommand(0xB0 | page);
        sendCommand(0x00);
        sendCommand(0x10);
        sendData(testPattern, sizeof(testPattern));
    }
}

/*
 * 5x7 character fonts
 */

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

static const uint8_t FONT_F[5] = {
    0x7F, 0x09, 0x09, 0x09, 0x01
};

static const uint8_t FONT_A[5] = {
    0x7E, 0x11, 0x11, 0x11, 0x7E
};

static const uint8_t FONT_N[5] = {
    0x7F, 0x02, 0x04, 0x08, 0x7F
};

static const uint8_t FONT_G[5] = {
    0x3E, 0x41, 0x49, 0x49, 0x7A
};

static const uint8_t FONT_O[5] = {
    0x3E, 0x41, 0x41, 0x41, 0x3E
};

static const uint8_t FONT_D[5] = {
    0x7F, 0x41, 0x41, 0x22, 0x1C
};

static const uint8_t FONT_B[5] = {
    0x7F, 0x49, 0x49, 0x49, 0x36
};

static const uint8_t FONT_Q[5] = {
    0x3E, 0x41, 0x51, 0x21, 0x5E
};

static const uint8_t FONT_LOWER_M[5] = {
    0x7C, 0x04, 0x18, 0x04, 0x78
};

static const uint8_t FONT_LOWER_G[5] = {
    0x18, 0xA4, 0xA4, 0xA4, 0x7C
};

static const uint8_t* getCharacter(char character)
{
    if (character >= '0' && character <= '9') {
        return FONT_DIGITS[character - '0'];
    }

    switch (character) {
        case ' ': return FONT_SPACE;
        case '.': return FONT_DOT;
        case ':': return FONT_COLON;
        case '-': return FONT_MINUS;
        case '%': return FONT_PERCENT;

        case 'T': return FONT_T;
        case 'H': return FONT_H;
        case 'P': return FONT_P;
        case 'M': return FONT_M;
        case 'C': return FONT_C;
        case 'F': return FONT_F;
        case 'A': return FONT_A;
        case 'N': return FONT_N;
        case 'G': return FONT_G;
        case 'O': return FONT_O;
        case 'D': return FONT_D;
        case 'B': return FONT_B;
        case 'Q': return FONT_Q;

        case 'm': return FONT_LOWER_M;
        case 'g': return FONT_LOWER_G;

        default:
            return FONT_SPACE;
    }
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

        for (uint8_t i = 0; i < 5; i++) {
            displayBuffer[
                page * 128 + column + i
            ] = character[i];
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
    char line[32];

    /*
     * OLED layout:
     *
     * T:30.4 C
     * H:26.3%
     * P:101.3 mmHG
     *
     * PM1: 2.0
     * PM2.5: 6.3       AQ:GOOD
     * PM10: 7.3        FAN:0%
     */

    // No blank lines between T, H, and P.
    snprintf(
        line,
        sizeof(line),
        "T:%.1f C",
        bmeReadings.temperature
    );
    writeText(displayBuffer, 0, 0, line);

    snprintf(
        line,
        sizeof(line),
        "H:%.1f%%",
        bmeReadings.humidity
    );
    writeText(displayBuffer, 1, 0, line);

    snprintf(
        line,
        sizeof(line),
        "P:%.1f mmHG",
        bmeReadings.pressure / 133.3224f
    );
    writeText(displayBuffer, 2, 0, line);

    /*
     * Page 3 is intentionally blank.
     * This creates a space between pressure and PM1.0.
     */

    snprintf(
        line,
        sizeof(line),
        "PM1: %.1f",
        bmvReadings.pm1
    );
    writeText(displayBuffer, 4, 0, line);

    snprintf(
        line,
        sizeof(line),
        "PM2.5: %.1f",
        bmvReadings.pm2_5
    );
    writeText(displayBuffer, 5, 0, line);

    // Air quality appears in the lower-right column.
    if (g_fan_speed_percent >= 100) {
        snprintf(line, sizeof(line), "AQ:BAD");
    } else if (g_fan_speed_percent >= 50) {
        snprintf(line, sizeof(line), "AQ:MOD");
    } else {
        snprintf(line, sizeof(line), "AQ:GOOD");
    }

    writeText(displayBuffer, 5, 78, line);

    snprintf(
        line,
        sizeof(line),
        "PM10: %.1f",
        bmvReadings.pm10
    );
    writeText(displayBuffer, 6, 0, line);

    // Fan speed appears in the lower-right column.
    snprintf(
        line,
        sizeof(line),
        "FAN:%d%%",
        (int)g_fan_speed_percent
    );
    writeText(displayBuffer, 6, 78, line);

    // Send all eight pages to the OLED.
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
