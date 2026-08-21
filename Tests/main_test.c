#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"
#include "../App/Inc/task_storage.h"
#include "../App/Drivers/Inc/mpu6050.h"
#include "../App/Drivers/Inc/bme280.h"

static uint8_t mock_i2c_bus[256];

static bool mock_write(uint8_t dev, uint8_t reg, const uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) {
        mock_i2c_bus[reg + i] = data[i];
    }
    return true;
}

static bool mock_read(uint8_t dev, uint8_t reg, uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) {
        data[i] = mock_i2c_bus[reg + i];
    }
    return true;
}

int main() {
    printf("=== Testes de Unidade: Storage Engine & Pipeline de Telemetria ===\n");

    // 1. Validar Drivers I2C
    mock_i2c_bus[MPU6050_REG_WHO_AM_I] = MPU6050_WHO_AM_I_VAL;
    MPU6050_Interface_t mpu_iface = { .write = mock_write, .read = mock_read };
    assert(MPU6050_Init(&mpu_iface) == MPU6050_OK);

    memset(mock_i2c_bus, 0, sizeof(mock_i2c_bus));
    mock_i2c_bus[BME280_REG_CHIP_ID] = BME280_CHIP_ID_VAL;
    mock_i2c_bus[BME280_REG_CALIB_00 + 0] = 0x70;
    mock_i2c_bus[BME280_REG_CALIB_00 + 1] = 0x6B;
    BME280_Handle_t bme_dev = { .iface = { .write = mock_write, .read = mock_read } };
    assert(BME280_Init(&bme_dev) == BME280_OK);
    printf("[PASS] Drivers base verificados.\n");

    // 2. Testar Pipeline do Storage
    StorageBuffer_t storage_buf;
    Storage_InitBuffer(&storage_buf);
    assert(storage_buf.count == 0);

    bool should_flush = false;
    SensorPayload_t sample = {
        .timestamp_ms = 1000,
        .accel_raw_x = 10,
        .accel_raw_y = -20,
        .accel_raw_z = 16384,
        .accel_rms_g = 1.002f,
        .temperature_c = 25.5f,
        .humidity_pct = 50.0f,
        .pressure_hpa = 1013.25f,
        .is_anomaly_detected = false
    };

    // Inserir amostras até encher o buffer de rajada
    for (int i = 0; i < STORAGE_BUFFER_CAPACITY; i++) {
        sample.timestamp_ms = 1000 + (i * 100);
        Storage_PushSample(&storage_buf, &sample, &should_flush);
        if (i < STORAGE_BUFFER_CAPACITY - 1) {
            assert(should_flush == false);
        } else {
            assert(should_flush == true); // O último elemento deve disparar flush
        }
    }
    printf("[PASS] Storage buffer atingiu capacidade e acionou flush flag.\n");

    // 3. Testar Formatação do Bloco CSV para o Cartão SD
    char csv_output[1024];
    uint16_t bytes_formatted = Storage_FormatCSV(&storage_buf, csv_output, sizeof(csv_output));
    assert(bytes_formatted > 0);
    printf("[PASS] Serialização CSV gerada (%d bytes):\n---\n%s---\n", bytes_formatted, csv_output);

    printf("Todos os testes passaram com sucesso.\n");
    return 0;
}