//code for BMV080 Sensor will be added here. Dependant on Bosch BSEC library. 
//This library is not included in this repository due to licensing restrictions. 
//Please download the Bosch BSEC library from Bosch's official website and place it in the lib/BoschBSEC directory.

#include "BMV080Sensor.h"

#include <stdint.h>
#include <stdlib.h>

#include "driver/spi_master.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <cstdlib>
#include <cstdint>

namespace {
constexpr int BMV080_SCK_PIN  = 12;
constexpr int BMV080_MISO_PIN = 13;
constexpr int BMV080_MOSI_PIN = 11;
constexpr int BMV080_CS_PIN   = 10;

constexpr spi_host_device_t BMV080_SPI_HOST = SPI2_HOST;
constexpr int BMV080_SPI_FREQUENCY_HZ = 1000000;
}

// -----------------------------------------------------------------------------
// SPI setup
// -----------------------------------------------------------------------------

static bool initializeBMV080SPI(void** outputDevice)
{
    spi_bus_config_t busConfig = {};

    busConfig.miso_io_num = BMV080_MISO_PIN;
    busConfig.mosi_io_num = BMV080_MOSI_PIN;
    busConfig.sclk_io_num = BMV080_SCK_PIN;
    busConfig.quadwp_io_num = -1;
    busConfig.quadhd_io_num = -1;

    esp_err_t result = spi_bus_initialize(
        BMV080_SPI_HOST,
        &busConfig,
        SPI_DMA_CH_AUTO
    );

    if (result != ESP_OK) {
        return false;
    }

    spi_device_interface_config_t deviceConfig = {};

    deviceConfig.address_bits = 16;
    deviceConfig.clock_speed_hz = BMV080_SPI_FREQUENCY_HZ;
    deviceConfig.mode = 0;
    deviceConfig.spics_io_num = BMV080_CS_PIN;
    deviceConfig.queue_size = 1;

    spi_device_handle_t deviceHandle = nullptr;

    result = spi_bus_add_device(
        BMV080_SPI_HOST,
        &deviceConfig,
        &deviceHandle
    );

    if (result != ESP_OK) {
        spi_bus_free(BMV080_SPI_HOST);
        return false;
    }

    *outputDevice = deviceHandle;
    return true;
}

// -----------------------------------------------------------------------------
// BMV080 SPI read callback
// -----------------------------------------------------------------------------

static int8_t bmv080SPIRead(
    bmv080_sercom_handle_t sercomHandle,
    uint16_t header,
    uint16_t* payload,
    uint16_t payloadLength
) {
    if (sercomHandle == nullptr || payload == nullptr) {
        return -1;
    }

    spi_device_handle_t deviceHandle =
        static_cast<spi_device_handle_t>(sercomHandle);

    spi_transaction_ext_t transaction = {};

    transaction.base.flags =
        SPI_TRANS_VARIABLE_ADDR |
        SPI_TRANS_VARIABLE_CMD;

    transaction.base.addr = header;
    transaction.base.length = payloadLength * 16;
    transaction.base.rxlength = payloadLength * 16;
    transaction.base.tx_buffer = nullptr;
    transaction.base.rx_buffer = payload;

    transaction.command_bits = 0;
    transaction.address_bits = 16;
    transaction.dummy_bits = 0;

    esp_err_t result = spi_device_polling_transmit(
        deviceHandle,
        reinterpret_cast<spi_transaction_t*>(&transaction)
    );

    if (result != ESP_OK) {
        return -1;
    }

    // Bosch transfers each 16-bit word MSB first.
    for (uint16_t index = 0; index < payloadLength; index++) {
        payload[index] =
            static_cast<uint16_t>(
                (payload[index] << 8) |
                (payload[index] >> 8)
            );
    }

    return 0;
}

// -----------------------------------------------------------------------------
// BMV080 SPI write callback
// -----------------------------------------------------------------------------

static int8_t bmv080SPIWrite(
    bmv080_sercom_handle_t sercomHandle,
    uint16_t header,
    const uint16_t* payload,
    uint16_t payloadLength
) {
    if (sercomHandle == nullptr || payload == nullptr) {
        return -1;
    }

    spi_device_handle_t deviceHandle =
        static_cast<spi_device_handle_t>(sercomHandle);

    uint16_t* swappedPayload =
        static_cast<uint16_t*>(
            std::calloc(payloadLength, sizeof(uint16_t))
        );

    if (swappedPayload == nullptr) {
        return -1;
    }

    for (uint16_t index = 0; index < payloadLength; index++) {
        swappedPayload[index] =
            static_cast<uint16_t>(
                (payload[index] << 8) |
                (payload[index] >> 8)
            );
    }

    spi_transaction_ext_t transaction = {};

    transaction.base.flags =
        SPI_TRANS_VARIABLE_ADDR |
        SPI_TRANS_VARIABLE_CMD;

    transaction.base.addr = header;
    transaction.base.length = payloadLength * 16;
    transaction.base.tx_buffer = swappedPayload;
    transaction.base.rx_buffer = nullptr;

    transaction.command_bits = 0;
    transaction.address_bits = 16;
    transaction.dummy_bits = 0;

    esp_err_t result = spi_device_polling_transmit(
        deviceHandle,
        reinterpret_cast<spi_transaction_t*>(&transaction)
    );

    std::free(swappedPayload);

    return result == ESP_OK ? 0 : -1;
}

// -----------------------------------------------------------------------------
// BMV080 delay callback
// -----------------------------------------------------------------------------

static int8_t bmv080Delay(uint32_t milliseconds)
{
    vTaskDelay(pdMS_TO_TICKS(milliseconds));
    return 0;
}

// -----------------------------------------------------------------------------
// BMV080 initialization
// -----------------------------------------------------------------------------

bool BMV080::begin()
{
    status = false;
    hasData = false;
    latestData = SensorData{};

    if (!initializeBMV080SPI(&spiDevice)) {
        return false;
    }

    spi_device_handle_t deviceHandle =
        static_cast<spi_device_handle_t>(spiDevice);

    bmv080_status_code_t result = bmv080_open(
        &sensorHandle,
        static_cast<bmv080_sercom_handle_t>(deviceHandle),
        bmv080SPIRead,
        bmv080SPIWrite,
        bmv080Delay
    );

    if (result != E_BMV080_OK) {
        return false;
    }

    result = bmv080_reset(sensorHandle);

    if (result != E_BMV080_OK) {
        return false;
    }

    /*
     * Continuous mode produces one output approximately every second.
     * The application must call update() at least once per second.
     */
    result = bmv080_start_continuous_measurement(sensorHandle);

    if (result != E_BMV080_OK) {
        return false;
    }

    status = true;
    return true;
}

// -----------------------------------------------------------------------------
// Process pending BMV080 measurements
// -----------------------------------------------------------------------------

bool BMV080::update()
{
    if (!status || sensorHandle == nullptr) {
        return false;
    }

    bmv080_status_code_t result = bmv080_serve_interrupt(
        sensorHandle,
        BMV080::dataReadyCallback,
        this
    );

    return result == E_BMV080_OK;
}

// -----------------------------------------------------------------------------
// BMV080 data callback
// -----------------------------------------------------------------------------

void BMV080::dataReadyCallback(
    bmv080_output_t output,
    void* callbackParameters
) {
    if (callbackParameters == nullptr) {
        return;
    }

    BMV080* sensor =
        static_cast<BMV080*>(callbackParameters);

    sensor->storeOutput(output);
}

void BMV080::storeOutput(
    const bmv080_output_t& output
) {
    latestData.pm1 = output.pm1_mass_concentration;
    latestData.pm2_5 = output.pm2_5_mass_concentration;
    latestData.pm10 = output.pm10_mass_concentration;

    hasData = true;

}

// -----------------------------------------------------------------------------
// Tick callback
// -----------------------------------------------------------------------------

uint32_t BMV080::getTickMilliseconds()
{
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}

// -----------------------------------------------------------------------------
// Return latest readings
// -----------------------------------------------------------------------------

bool BMV080::getData(
    SensorData& outputData
) const {
    if (!status || !hasData) {
        return false;
    }

    outputData = latestData;
    return true;
}