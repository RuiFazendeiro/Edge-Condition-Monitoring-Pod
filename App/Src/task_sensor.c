#include "task_sensor.h"
#include <math.h>

#define ACCEL_SCALE_FACTOR_2G  16384.0f

float Process_Vibration_RMS(const int16_t *samples, uint16_t length) {
    if (samples == 0 || length == 0) {
        return 0.0f;
    }
    
    float sum_squares = 0.0f;
    for (uint16_t i = 0; i < length; i++) {
        float g_val = (float)samples[i] / ACCEL_SCALE_FACTOR_2G;
        sum_squares += (g_val * g_val);
    }
    
    return sqrtf(sum_squares / (float)length);
}