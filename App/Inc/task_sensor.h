#ifndef TASK_SENSOR_H
#define TASK_SENSOR_H

#include "system_types.h"

// Protótipo de função para cálculo de RMS simples
float Process_Vibration_RMS(const int16_t *samples, uint16_t length);

#endif // TASK_SENSOR_H