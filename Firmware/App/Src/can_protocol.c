#include "can_protocol.h"
#include <string.h>

void CAN_Pack_AccelTelemetry(const SensorPayload_t *payload, CAN_Frame_t *out_frame) {
    if (payload == 0 || out_frame == 0) return;

    out_frame->id = CAN_ID_TELEMETRY_ACCEL;
    out_frame->dlc = 8;

    // Converte RMS (g) para escala de milig (1.000g -> 1000)
    uint16_t rms_mg = (uint16_t)(payload->accel_rms_g * 1000.0f);

    // Byte 0-1: RMS
    out_frame->data[0] = (uint8_t)(rms_mg >> 8);
    out_frame->data[1] = (uint8_t)(rms_mg & 0xFF);

    // Byte 2-3: Accel X
    out_frame->data[2] = (uint8_t)(payload->accel_raw_x >> 8);
    out_frame->data[3] = (uint8_t)(payload->accel_raw_x & 0xFF);

    // Byte 4-5: Accel Y
    out_frame->data[4] = (uint8_t)(payload->accel_raw_y >> 8);
    out_frame->data[5] = (uint8_t)(payload->accel_raw_y & 0xFF);

    // Byte 6-7: Accel Z
    out_frame->data[6] = (uint8_t)(payload->accel_raw_z >> 8);
    out_frame->data[7] = (uint8_t)(payload->accel_raw_z & 0xFF);
}

void CAN_Pack_EnvTelemetry(const SensorPayload_t *payload, CAN_Frame_t *out_frame) {
    if (payload == 0 || out_frame == 0) return;

    out_frame->id = CAN_ID_TELEMETRY_ENV;
    out_frame->dlc = 8;

    // Temp escalada x100 (ex: 25.50 C -> 2550)
    int16_t temp_scaled = (int16_t)(payload->temperature_c * 100.0f);
    // Humidade escalada x100 (ex: 50.00 % -> 5000)
    uint16_t hum_scaled = (uint16_t)(payload->humidity_pct * 100.0f);
    // Pressão em Pascals (ex: 1013.25 hPa -> 101325 Pa)
    uint32_t press_pa = (uint32_t)(payload->pressure_hpa * 100.0f);

    // Byte 0-1: Temp
    out_frame->data[0] = (uint8_t)(temp_scaled >> 8);
    out_frame->data[1] = (uint8_t)(temp_scaled & 0xFF);

    // Byte 2-3: Hum
    out_frame->data[2] = (uint8_t)(hum_scaled >> 8);
    out_frame->data[3] = (uint8_t)(hum_scaled & 0xFF);

    // Byte 4-7: Pressão
    out_frame->data[4] = (uint8_t)((press_pa >> 24) & 0xFF);
    out_frame->data[5] = (uint8_t)((press_pa >> 16) & 0xFF);
    out_frame->data[6] = (uint8_t)((press_pa >> 8) & 0xFF);
    out_frame->data[7] = (uint8_t)(press_pa & 0xFF);
}

void CAN_Pack_EmergencyAlarm(const SystemAlarm_t *alarm, CAN_Frame_t *out_frame) {
    if (alarm == 0 || out_frame == 0) return;

    out_frame->id = CAN_ID_EMERGENCY_ALARM;
    out_frame->dlc = 8;

    // Byte 0: Alarm Code
    out_frame->data[0] = (uint8_t)alarm->code;

    // Byte 1-2: Valor de disparo escalado x100
    int16_t val_scaled = (int16_t)(alarm->trigger_value * 100.0f);
    out_frame->data[1] = (uint8_t)(val_scaled >> 8);
    out_frame->data[2] = (uint8_t)(val_scaled & 0xFF);

    // Byte 3: Reservado
    out_frame->data[3] = 0x00;

    // Byte 4-7: Timestamp (ms)
    out_frame->data[4] = (uint8_t)((alarm->timestamp_ms >> 24) & 0xFF);
    out_frame->data[5] = (uint8_t)((alarm->timestamp_ms >> 16) & 0xFF);
    out_frame->data[6] = (uint8_t)((alarm->timestamp_ms >> 8) & 0xFF);
    out_frame->data[7] = (uint8_t)(alarm->timestamp_ms & 0xFF);
}