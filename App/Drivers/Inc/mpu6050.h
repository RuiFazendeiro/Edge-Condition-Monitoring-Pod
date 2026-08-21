#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include <stdbool.h>

#define MPU6050_I2C_ADDR       (0x68 << 1)
#define MPU6050_REG_PWR_MGMT_1 0x6B
#define MPU6050_REG_ACCEL_XOUT 0x3B
#define MPU6050_REG_WHO_AM_I   0x75
#define MPU6050_WHO_AM_I_VAL   0x68

// Tipos de retorno
typedef enum {
    MPU6050_OK = 0,
    MPU6050_ERR_COMM,
    MPU6050_ERR_ID
} MPU6050_Status_t;

// Raw data container
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} MPU6050_RawData_t;

// Assinaturas para injeção de dependência I2C
typedef bool (*i2c_write_fn)(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len);
typedef bool (*i2c_read_fn)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);

typedef struct {
    i2c_write_fn write;
    i2c_read_fn  read;
} MPU6050_Interface_t;

// API do Driver
MPU6050_Status_t MPU6050_Init(const MPU6050_Interface_t *interface);
MPU6050_Status_t MPU6050_ReadAccel(const MPU6050_Interface_t *interface, MPU6050_RawData_t *out_data);

#endif // MPU6050_H