#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"
#include "../App/Inc/task_storage.h"
#include "../App/Inc/can_protocol.h"
#include "../App/Drivers/Inc/mpu6050.h"
#include "../App/Drivers/Inc/bme280.h"

static uint8_t mock_i2c_bus[256];

static bool mock_write(uint8_t dev, uint8_t reg, const uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) mock_i2c_bus[reg + i] = data[i];
    return true;
}

static bool mock_read(uint8_t dev, uint8_t reg, uint8_t *data, uint16_t len) {
    (void)dev;
    for (uint16_t i = 0; i < len; i++) data[i] = mock_i2c_bus[reg + i];
    return true;
}

int main() {
    printf("=== Testes de Unidade: CAN Bus Protocol Engine ===\n");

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

    // 2. Testar Empacotamento CAN - Telemetria Acelerómetro
    SensorPayload_t payload = {
        .timestamp_ms = 5000,
        .accel_raw_x = 100,
        .accel_raw_y = -200,
        .accel_raw_z = 16384,
        .accel_rms_g = 1.050f,
        .temperature_c = 42.75f,
        .humidity_pct = 65.50f,
        .pressure_hpa = 1013.25f,
        .is_anomaly_detected = false
    };

    CAN_Frame_t frame_accel;
    CAN_Pack_AccelTelemetry(&payload, &frame_accel);
    assert(frame_accel.id == CAN_ID_TELEMETRY_ACCEL);
    assert(frame_accel.dlc == 8);
    // Verificar se o RMS de 1.050g foi convertido para 1050 (0x041A)
    uint16_t unpacked_rms = (frame_accel.data[0] << 8) | frame_accel.data[1];
    assert(unpacked_rms == 1050);
    printf("[PASS] CAN Frame 0x301 (Aceleração/RMS) validado.\n");

    // 3. Testar Empacotamento CAN - Telemetria Ambiental
    CAN_Frame_t frame_env;
    CAN_Pack_EnvTelemetry(&payload, &frame_env);
    assert(frame_env.id == CAN_ID_TELEMETRY_ENV);
    // Verificar se 42.75 C foi convertido para 4275 (0x10B3)
    int16_t unpacked_temp = (int16_t)((frame_env.data[0] << 8) | frame_env.data[1]);
    assert(unpacked_temp == 4275);
    printf("[PASS] CAN Frame 0x302 (Ambiente) validado.\n");

    // 4. Testar Frame de Emergência / Alarme
    SystemAlarm_t alarm = {
        .timestamp_ms = 123456,
        .code = ALARM_OVERTEMP,
        .trigger_value = 85.5f
    };

    CAN_Frame_t frame_alarm;
    CAN_Pack_EmergencyAlarm(&alarm, &frame_alarm);
    assert(frame_alarm.id == CAN_ID_EMERGENCY_ALARM);
    assert(frame_alarm.data[0] == ALARM_OVERTEMP);
    int16_t unpacked_trigger = (int16_t)((frame_alarm.data[1] << 8) | frame_alarm.data[2]);
    assert(unpacked_trigger == 8550);
    printf("[PASS] CAN Frame 0x100 (Alarme de Emergência) validado.\n");

    printf("Todos os testes passaram com sucesso.\n");
    return 0;
}