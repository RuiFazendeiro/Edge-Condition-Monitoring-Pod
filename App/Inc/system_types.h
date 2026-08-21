#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H

#include <stdint.h>
#include <stdbool.h>

// Estrutura de dados agregada de telemetria
typedef struct {
    uint32_t timestamp_ms;
    
    // Variáveis de Vibração / Inércia (MPU6050)
    int16_t accel_raw_x;
    int16_t accel_raw_y;
    int16_t accel_raw_z;
    float accel_rms_g;
    
    // Variáveis Ambientais (BME280)
    float temperature_c;
    float humidity_pct;
    float pressure_hpa;
    
    // Flags de Estado
    bool is_anomaly_detected;
} SensorPayload_t;

// Tipos de Alarmes Industriais
typedef enum {
    ALARM_NONE = 0,
    ALARM_OVERTEMP,
    ALARM_HIGH_VIBRATION,
    ALARM_HARDWARE_FAULT
} AlarmCode_t;

typedef struct {
    uint32_t timestamp_ms;
    AlarmCode_t code;
    float trigger_value;
} SystemAlarm_t;

#endif // SYSTEM_TYPES_H