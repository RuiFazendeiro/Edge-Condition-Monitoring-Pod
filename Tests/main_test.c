#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"
#include "../App/Drivers/Inc/mpu6050.h"

// Memória simulada do sensor
static uint8_t mock_registers[256];

static bool mock_i2c_write(uint8_t dev, uint8_t reg, const uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) {
        mock_registers[reg + i] = data[i];
    }
    return true;
}

static bool mock_i2c_read(uint8_t dev, uint8_t reg, uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) {
        data[i] = mock_registers[reg + i];
    }
    return true;
}

int main() {
    printf("=== Testes de Unidade: Driver MPU6050 e Analytics ===\n");

    // 1. Inicializar registos simulados
    memset(mock_registers, 0, sizeof(mock_registers));
    mock_registers[MPU6050_REG_WHO_AM_I] = MPU6050_WHO_AM_I_VAL;
    mock_registers[MPU6050_REG_PWR_MGMT_1] = 0x40; // Inicialmente em Sleep

    MPU6050_Interface_t iface = {
        .write = mock_i2c_write,
        .read  = mock_i2c_read
    };

    // 2. Testar Inicialização
    MPU6050_Status_t status = MPU6050_Init(&iface);
    assert(status == MPU6050_OK);
    assert(mock_registers[MPU6050_REG_PWR_MGMT_1] == 0x00); // Garante que acordou
    printf("[PASS] MPU6050_Init acordou o sensor com sucesso.\n");

    // 3. Testar Leitura dos Eixos com injeção de valores simulados (+1G em Z)
    // 16384 LSB = 0x4000
    mock_registers[MPU6050_REG_ACCEL_XOUT + 0] = 0x00;
    mock_registers[MPU6050_REG_ACCEL_XOUT + 1] = 0x00;
    mock_registers[MPU6050_REG_ACCEL_XOUT + 2] = 0x00;
    mock_registers[MPU6050_REG_ACCEL_XOUT + 3] = 0x00;
    mock_registers[MPU6050_REG_ACCEL_XOUT + 4] = 0x40; // Z High
    mock_registers[MPU6050_REG_ACCEL_XOUT + 5] = 0x00; // Z Low

    MPU6050_RawData_t accel;
    status = MPU6050_ReadAccel(&iface, &accel);
    assert(status == MPU6050_OK);
    assert(accel.x == 0);
    assert(accel.y == 0);
    assert(accel.z == 16384);
    printf("[PASS] MPU6050_ReadAccel decodificou bytes corretamente: Z = %d LSB\n", accel.z);

    printf("Todos os testes passaram com sucesso.\n");
    return 0;
}