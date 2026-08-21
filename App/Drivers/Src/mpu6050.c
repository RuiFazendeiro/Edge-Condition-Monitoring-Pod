#include "mpu6050.h"

MPU6050_Status_t MPU6050_Init(const MPU6050_Interface_t *interface) {
    if (interface == 0 || interface->read == 0 || interface->write == 0) {
        return MPU6050_ERR_COMM;
    }

    // 1. Validar WHO_AM_I
    uint8_t who_am_i = 0;
    if (!interface->read(MPU6050_I2C_ADDR, MPU6050_REG_WHO_AM_I, &who_am_i, 1)) {
        return MPU6050_ERR_COMM;
    }
    if (who_am_i != MPU6050_WHO_AM_I_VAL) {
        return MPU6050_ERR_ID;
    }

    // 2. Acordar o sensor (tirar do Sleep Mode limpando PWR_MGMT_1)
    uint8_t pwr_mgmt = 0x00;
    if (!interface->write(MPU6050_I2C_ADDR, MPU6050_REG_PWR_MGMT_1, &pwr_mgmt, 1)) {
        return MPU6050_ERR_COMM;
    }

    return MPU6050_OK;
}

MPU6050_Status_t MPU6050_ReadAccel(const MPU6050_Interface_t *interface, MPU6050_RawData_t *out_data) {
    if (interface == 0 || interface->read == 0 || out_data == 0) {
        return MPU6050_ERR_COMM;
    }

    uint8_t raw_buf[6];
    // Leitura em rajada de 6 bytes (X_H, X_L, Y_H, Y_L, Z_H, Z_L)
    if (!interface->read(MPU6050_I2C_ADDR, MPU6050_REG_ACCEL_XOUT, raw_buf, 6)) {
        return MPU6050_ERR_COMM;
    }

    // Reconstrução Big-Endian do registo para int16_t
    out_data->x = (int16_t)((raw_buf[0] << 8) | raw_buf[1]);
    out_data->y = (int16_t)((raw_buf[2] << 8) | raw_buf[3]);
    out_data->z = (int16_t)((raw_buf[4] << 8) | raw_buf[5]);

    return MPU6050_OK;
}