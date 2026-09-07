#ifndef BME280_H
#define BME280_H

#include <stdint.h>
#include <stdbool.h>

#define BME280_I2C_ADDR           (0x76 << 1) // Ou 0x77 dependendo do pino SDO
#define BME280_REG_CHIP_ID        0xD0
#define BME280_CHIP_ID_VAL        0x60
#define BME280_REG_CTRL_HUM       0xF2
#define BME280_REG_CTRL_MEAS      0xF4
#define BME280_REG_CONFIG         0xF5
#define BME280_REG_PRESS_MSB      0xF7
#define BME280_REG_CALIB_00       0x88
#define BME280_REG_CALIB_26       0xE1

typedef enum {
    BME280_OK = 0,
    BME280_ERR_COMM,
    BME280_ERR_ID
} BME280_Status_t;

typedef struct {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
    uint8_t  dig_H1;
    int16_t  dig_H2;
    uint8_t  dig_H3;
    int16_t  dig_H4;
    int16_t  dig_H5;
    int8_t   dig_H6;
} BME280_CalibData_t;

typedef struct {
    float temperature; // ºC
    float pressure;    // hPa
    float humidity;    // %
} BME280_Data_t;

typedef bool (*bme280_write_fn)(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len);
typedef bool (*bme280_read_fn)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);

typedef struct {
    bme280_write_fn write;
    bme280_read_fn  read;
} BME280_Interface_t;

typedef struct {
    BME280_Interface_t iface;
    BME280_CalibData_t calib;
    int32_t t_fine;
} BME280_Handle_t;

BME280_Status_t BME280_Init(BME280_Handle_t *dev);
BME280_Status_t BME280_ReadData(BME280_Handle_t *dev, BME280_Data_t *out_data);

#endif // BME280_H