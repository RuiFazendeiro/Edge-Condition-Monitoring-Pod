#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"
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
    printf("=== Testes de Unidade: MPU6050, BME280 e Edge Engine ===\n");

    // 1. Setup MPU6050
    mock_i2c_bus[MPU6050_REG_WHO_AM_I] = MPU6050_WHO_AM_I_VAL;
    MPU6050_Interface_t mpu_iface = { .write = mock_write, .read = mock_read };
    assert(MPU6050_Init(&mpu_iface) == MPU6050_OK);
    printf("[PASS] MPU6050 validado.\n");

    // 2. Setup BME280
    memset(mock_i2c_bus, 0, sizeof(mock_i2c_bus));
    mock_i2c_bus[BME280_REG_CHIP_ID] = BME280_CHIP_ID_VAL;
    
    // Injeção de coeficientes de calibração fictícios mas válidos
    mock_i2c_bus[BME280_REG_CALIB_00 + 0] = 0x70; // dig_T1 (27504)
    mock_i2c_bus[BME280_REG_CALIB_00 + 1] = 0x6B;
    mock_i2c_bus[BME280_REG_CALIB_00 + 2] = 0x48; // dig_T2 (26440)
    mock_i2c_bus[BME280_REG_CALIB_00 + 3] = 0x67;
    mock_i2c_bus[BME280_REG_CALIB_00 + 4] = 0x32; // dig_T3 (-1000)
    mock_i2c_bus[BME280_REG_CALIB_00 + 5] = 0xFC;

    BME280_Handle_t bme_dev = {
        .iface = { .write = mock_write, .read = mock_read }
    };
    assert(BME280_Init(&bme_dev) == BME280_OK);
    printf("[PASS] BME280 Inicializado e calibrado.\n");

    // Simular leitura ADC de temperatura (ex: ~25.0 C)
    mock_i2c_bus[BME280_REG_PRESS_MSB + 3] = 0x7E;
    mock_i2c_bus[BME280_REG_PRESS_MSB + 4] = 0xED;
    mock_i2c_bus[BME280_REG_PRESS_MSB + 5] = 0x00;

    BME280_Data_t bme_data;
    assert(BME280_ReadData(&bme_dev, &bme_data) == BME280_OK);
    printf("[PASS] BME280 Leitura compensada calculada: %.2f C\n", bme_data.temperature);

    printf("Todos os módulos compilaram e passaram os testes.\n");
    return 0;
}