#include "bme280.h"

static bool read_calibration_data(BME280_Handle_t *dev) {
    uint8_t buf[26];
    if (!dev->iface.read(BME280_I2C_ADDR, BME280_REG_CALIB_00, buf, 24)) {
        return false;
    }

    dev->calib.dig_T1 = (uint16_t)((buf[1] << 8) | buf[0]);
    dev->calib.dig_T2 = (int16_t)((buf[3] << 8) | buf[2]);
    dev->calib.dig_T3 = (int16_t)((buf[5] << 8) | buf[4]);
    dev->calib.dig_P1 = (uint16_t)((buf[7] << 8) | buf[6]);
    dev->calib.dig_P2 = (int16_t)((buf[9] << 8) | buf[8]);
    dev->calib.dig_P3 = (int16_t)((buf[11] << 8) | buf[10]);
    dev->calib.dig_P4 = (int16_t)((buf[13] << 8) | buf[12]);
    dev->calib.dig_P5 = (int16_t)((buf[15] << 8) | buf[14]);
    dev->calib.dig_P6 = (int16_t)((buf[17] << 8) | buf[16]);
    dev->calib.dig_P7 = (int16_t)((buf[19] << 8) | buf[18]);
    dev->calib.dig_P8 = (int16_t)((buf[21] << 8) | buf[20]);
    dev->calib.dig_P9 = (int16_t)((buf[23] << 8) | buf[22]);

    if (!dev->iface.read(BME280_I2C_ADDR, 0xA1, &dev->calib.dig_H1, 1)) {
        return false;
    }

    uint8_t h_buf[7];
    if (!dev->iface.read(BME280_I2C_ADDR, BME280_REG_CALIB_26, h_buf, 7)) {
        return false;
    }
    dev->calib.dig_H2 = (int16_t)((h_buf[1] << 8) | h_buf[0]);
    dev->calib.dig_H3 = h_buf[2];
    dev->calib.dig_H4 = (int16_t)((h_buf[3] << 4) | (h_buf[4] & 0x0F));
    dev->calib.dig_H5 = (int16_t)((h_buf[5] << 4) | (h_buf[4] >> 4));
    dev->calib.dig_H6 = (int8_t)h_buf[6];

    return true;
}

BME280_Status_t BME280_Init(BME280_Handle_t *dev) {
    if (dev == 0 || dev->iface.read == 0 || dev->iface.write == 0) {
        return BME280_ERR_COMM;
    }

    uint8_t chip_id = 0;
    if (!dev->iface.read(BME280_I2C_ADDR, BME280_REG_CHIP_ID, &chip_id, 1)) {
        return BME280_ERR_COMM;
    }
    if (chip_id != BME280_CHIP_ID_VAL) {
        return BME280_ERR_ID;
    }

    if (!read_calibration_data(dev)) {
        return BME280_ERR_COMM;
    }

    // Configuração: Oversampling x1 Humidade, x1 Temp, x1 Press, Modo Normal
    uint8_t ctrl_hum = 0x01;
    uint8_t ctrl_meas = (0x01 << 5) | (0x01 << 2) | 0x03; // osrs_t(1), osrs_p(1), mode(normal)

    if (!dev->iface.write(BME280_I2C_ADDR, BME280_REG_CTRL_HUM, &ctrl_hum, 1)) {
        return BME280_ERR_COMM;
    }
    if (!dev->iface.write(BME280_I2C_ADDR, BME280_REG_CTRL_MEAS, &ctrl_meas, 1)) {
        return BME280_ERR_COMM;
    }

    return BME280_OK;
}

static float compensate_temperature(BME280_Handle_t *dev, int32_t adc_T) {
    int32_t var1 = ((((adc_T >> 3) - ((int32_t)dev->calib.dig_T1 << 1))) * ((int32_t)dev->calib.dig_T2)) >> 11;
    int32_t var2 = (((((adc_T >> 4) - ((int32_t)dev->calib.dig_T1)) * ((adc_T >> 4) - ((int32_t)dev->calib.dig_T1))) >> 12) * ((int32_t)dev->calib.dig_T3)) >> 14;
    dev->t_fine = var1 + var2;
    return (float)((dev->t_fine * 5 + 128) >> 8) / 100.0f;
}

static float compensate_pressure(BME280_Handle_t *dev, int32_t adc_P) {
    int64_t var1 = ((int64_t)dev->t_fine) - 128000;
    int64_t var2 = var1 * var1 * (int64_t)dev->calib.dig_P6;
    var2 = var2 + ((var1 * (int64_t)dev->calib.dig_P5) << 17);
    var2 = var2 + (((int64_t)dev->calib.dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dev->calib.dig_P3) >> 8) + ((var1 * (int64_t)dev->calib.dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dev->calib.dig_P1) >> 33;

    if (var1 == 0) {
        return 0.0f; // Evitar divisão por zero
    }

    int64_t p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dev->calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dev->calib.dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)dev->calib.dig_P7) << 4);

    return (float)p / 25600.0f; // Conversão para hPa
}

static float compensate_humidity(BME280_Handle_t *dev, int32_t adc_H) {
    int32_t v_x1_u32r = (dev->t_fine - ((int32_t)76800));
    v_x1_u32r = (((((adc_H << 14) - (((int32_t)dev->calib.dig_H4) << 20) - (((int32_t)dev->calib.dig_H5) * v_x1_u32r)) +
                   ((int32_t)16384)) >> 15) * (((((((v_x1_u32r * ((int32_t)dev->calib.dig_H6)) >> 10) *
                   (((v_x1_u32r * ((int32_t)dev->calib.dig_H3)) >> 11) + ((int32_t)32768))) >> 10) + ((int32_t)2097152)) *
                   ((int32_t)dev->calib.dig_H2) + 8192) >> 14));
    v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * ((int32_t)dev->calib.dig_H1)) >> 4));
    v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
    v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);
    return (float)(v_x1_u32r >> 12) / 1024.0f;
}

BME280_Status_t BME280_ReadData(BME280_Handle_t *dev, BME280_Data_t *out_data) {
    if (dev == 0 || out_data == 0) {
        return BME280_ERR_COMM;
    }

    uint8_t buf[8];
    if (!dev->iface.read(BME280_I2C_ADDR, BME280_REG_PRESS_MSB, buf, 8)) {
        return BME280_ERR_COMM;
    }

    int32_t adc_P = (int32_t)(((uint32_t)buf[0] << 12) | ((uint32_t)buf[1] << 4) | ((uint32_t)buf[2] >> 4));
    int32_t adc_T = (int32_t)(((uint32_t)buf[3] << 12) | ((uint32_t)buf[4] << 4) | ((uint32_t)buf[5] >> 4));
    int32_t adc_H = (int32_t)(((uint32_t)buf[6] << 8)  | (uint32_t)buf[7]);

    // A compensação de temperatura DEVE ser calculada primeiro para definir dev->t_fine
    out_data->temperature = compensate_temperature(dev, adc_T);
    out_data->pressure    = compensate_pressure(dev, adc_P);
    out_data->humidity    = compensate_humidity(dev, adc_H);

    return BME280_OK;
}