#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include "system_types.h"
#include <stdint.h>
#include <stdbool.h>

#define CAN_ID_EMERGENCY_ALARM  0x100
#define CAN_ID_TELEMETRY_ACCEL  0x301
#define CAN_ID_TELEMETRY_ENV    0x302

typedef struct {
    uint32_t id;
    uint8_t  dlc;        // Data Length Code (típico: 8)
    uint8_t  data[8];
} CAN_Frame_t;

// Serialização de Frames
void CAN_Pack_AccelTelemetry(const SensorPayload_t *payload, CAN_Frame_t *out_frame);
void CAN_Pack_EnvTelemetry(const SensorPayload_t *payload, CAN_Frame_t *out_frame);
void CAN_Pack_EmergencyAlarm(const SystemAlarm_t *alarm, CAN_Frame_t *out_frame);

#endif // CAN_PROTOCOL_H