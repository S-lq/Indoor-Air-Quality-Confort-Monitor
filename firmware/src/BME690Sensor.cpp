//code for BME690 Sensor will be added here. Dependant on Bosch BSEC library. 
//This library is not included in this repository due to licensing restrictions. 
//Please download the Bosch BSEC library from Bosch's official website and place it in the lib/BoschBSEC directory.

#include "BME690Sensor.h"
#include "misc.h"
#include "SensorData.h"

#include <cstring>
#include "esp_rom_sys.h"

extern "C" {
#include "bme69x.h"
}

static struct bme69x_dev bmeSensor = {};
static struct bme69x_conf bmeConfig = {};
static struct bme69x_heatr_conf heaterConfig = {};

static uint8_t bmeSensorAddress = BME690_ADDR;


/*********************************************************************************************
 * BME690I2C SETUP
 ********************************************************************************************/

bool initializeBME690I2C() {
    i2c_master_bus_config_t busConfig = {};

    busConfig.clk_source = I2C_CLK_SRC_DEFAULT;
    busConfig.i2c_port = I2C_NUM_0;
    busConfig.scl_io_num = BME690_SCL_PIN;
    busConfig.sda_io_num = BME690_SDA_PIN;
    busConfig.glitch_ignore_cnt = 7;
    busConfig.flags.enable_internal_pullup = true;

    esp_err_t result = i2c_new_master_bus(
        &busConfig,
        &bmeBusHandle
    );

    if (result != ESP_OK) {
        return false;
    }

    i2c_device_config_t deviceConfig = {};

    deviceConfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    deviceConfig.device_address = BME690_ADDR;
    deviceConfig.scl_speed_hz = 100000;

    result = i2c_master_bus_add_device(
        bmeBusHandle,
        &deviceConfig,
        &bmeDeviceHandle
    );

    return result == ESP_OK;
}

/*********************************************************************************************
 * BME690 Connection Test
 ********************************************************************************************/

bool testBME690Connection() {
    if (bmeBusHandle == nullptr) {
        return false;
    }

    esp_err_t result = i2c_master_probe(
        bmeBusHandle,
        BME690_ADDR,
        1000
    );

    return result == ESP_OK;
}

// -----------------------------------------------------------------------------
// I2C read callback used by the Bosch driver
// -----------------------------------------------------------------------------

static BME69X_INTF_RET_TYPE bmeI2CRead(
    uint8_t registerAddress,
    uint8_t* data,
    uint32_t length,
    void* interfacePointer
) {
    (void)interfacePointer;

    if (bmeDeviceHandle == nullptr) {
        return -1;
    }

    esp_err_t result = i2c_master_transmit_receive(
        bmeDeviceHandle,
        &registerAddress,
        1,
        data,
        length,
        1000
    );

    if (result != ESP_OK) {
        return -1;
    }

    return 0;
}

// -----------------------------------------------------------------------------
// I2C write callback used by the Bosch driver
// -----------------------------------------------------------------------------

static BME69X_INTF_RET_TYPE bmeI2CWrite(
    uint8_t registerAddress,
    const uint8_t* data,
    uint32_t length,
    void* interfacePointer
) {
    (void)interfacePointer;

    if (bmeDeviceHandle == nullptr) {
        return -1;
    }

    if (length > 256) {
        return -1;
    }

    uint8_t writeBuffer[257];

    writeBuffer[0] = registerAddress;

    std::memcpy(
        &writeBuffer[1],
        data,
        length
    );

    esp_err_t result = i2c_master_transmit(
        bmeDeviceHandle,
        writeBuffer,
        length + 1,
        1000
    );

    if (result != ESP_OK) {
        return -1;
    }

    return 0;
}

// -----------------------------------------------------------------------------
// Delay callback used by the Bosch driver
// -----------------------------------------------------------------------------

static void bmeDelayMicroseconds(
    uint32_t microseconds,
    void* interfacePointer
) {
    (void)interfacePointer;

    esp_rom_delay_us(microseconds);
}

// -----------------------------------------------------------------------------
// Initialize the BME690
// -----------------------------------------------------------------------------

bool BME690::begin() {
    status = false;
    hasData = false;
    latestData = SensorData{};

    if (!initializeBME690I2C()) {
        return false;
    }

    if (!testBME690Connection()) {
        return false;
    }

    // Configure callbacks before initializing the Bosch driver.
    std::memset(
        &bmeSensor,
        0,
        sizeof(bmeSensor)
    );

    bmeSensor.read = bmeI2CRead;
    bmeSensor.write = bmeI2CWrite;
    bmeSensor.delay_us = bmeDelayMicroseconds;

    bmeSensor.intf = BME69X_I2C_INTF;
    bmeSensor.intf_ptr = &bmeSensorAddress;
    bmeSensor.amb_temp = 25;

    // Initialize the Bosch BME69x driver.
    int8_t result = bme69x_init(&bmeSensor);

    if (result != BME69X_OK) {
        return false;
    }

    // Read the current sensor configuration.
    result = bme69x_get_conf(
        &bmeConfig,
        &bmeSensor
    );

    if (result != BME69X_OK) {
        return false;
    }

    // Configure oversampling.
    bmeConfig.filter = BME69X_FILTER_OFF;
    bmeConfig.odr = BME69X_ODR_NONE;
    bmeConfig.os_hum = BME69X_OS_16X;
    bmeConfig.os_temp = BME69X_OS_16X;
    bmeConfig.os_pres = BME69X_OS_16X;

    result = bme69x_set_conf(
        &bmeConfig,
        &bmeSensor
    );

    if (result != BME69X_OK) {
        return false;
    }

    // Disable the gas heater for raw temperature/humidity/pressure testing.
    std::memset(
        &heaterConfig,
        0,
        sizeof(heaterConfig)
    );

    heaterConfig.enable = BME69X_DISABLE;

    result = bme69x_set_heatr_conf(
        BME69X_FORCED_MODE,
        &heaterConfig,
        &bmeSensor
    );

    if (result != BME69X_OK) {
        return false;
    }

    status = true;
    return true;
}


// -----------------------------------------------------------------------------
// Read temperature, humidity, and pressure
// -----------------------------------------------------------------------------

bool BME690::update() {
    if (!status) {
        return false;
    }

    int8_t result = bme69x_set_op_mode(
        BME69X_FORCED_MODE,
        &bmeSensor
    );

    if (result != BME69X_OK) {
        return false;
    }

    uint32_t measurementDuration =
        bme69x_get_meas_dur(
            BME69X_FORCED_MODE,
            &bmeConfig,
            &bmeSensor
        );

    bmeDelayMicroseconds(
        measurementDuration + 5000,
        nullptr
    );

    struct bme69x_data sensorReading = {};
    uint8_t numberOfFields = 0;

    result = bme69x_get_data(
        BME69X_FORCED_MODE,
        &sensorReading,
        &numberOfFields,
        &bmeSensor
    );

    if (result != BME69X_OK || numberOfFields == 0) {
        return false;
    }

#ifdef BME69X_USE_FPU
    latestData.temperature = sensorReading.temperature;
    latestData.humidity = sensorReading.humidity;
#else
    latestData.temperature =
        sensorReading.temperature / 100.0f;

    latestData.humidity =
        sensorReading.humidity / 1024.0f;
#endif

    latestData.pressure = sensorReading.pressure;

    hasData = true;
    return true;
}

// -----------------------------------------------------------------------------
// Return latest valid data
// -----------------------------------------------------------------------------

bool BME690::getData(
    SensorData& outputData
) const {
    if (!status || !hasData) {
        return false;
    }

    outputData = latestData;
    return true;
}