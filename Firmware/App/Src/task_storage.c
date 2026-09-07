#include "task_storage.h"
#include <stdio.h>
#include <string.h>

void Storage_InitBuffer(StorageBuffer_t *buf) {
    if (buf == 0) return;
    buf->count = 0;
    memset(buf->buffer, 0, sizeof(buf->buffer));
}

bool Storage_PushSample(StorageBuffer_t *buf, const SensorPayload_t *sample, bool *out_should_flush) {
    if (buf == 0 || sample == 0 || out_should_flush == 0) {
        return false;
    }

    if (buf->count < STORAGE_BUFFER_CAPACITY) {
        buf->buffer[buf->count] = *sample;
        buf->count++;
    }

    // Sinaliza flush se o buffer estiver cheio
    if (buf->count >= STORAGE_BUFFER_CAPACITY) {
        *out_should_flush = true;
    } else {
        *out_should_flush = false;
    }

    return true;
}

uint16_t Storage_FormatCSV(const StorageBuffer_t *buf, char *out_csv_str, uint16_t max_len) {
    if (buf == 0 || out_csv_str == 0 || max_len == 0 || buf->count == 0) {
        return 0;
    }

    uint16_t written = 0;
    out_csv_str[0] = '\0';

    for (uint16_t i = 0; i < buf->count; i++) {
        char line[128];
        const SensorPayload_t *p = &buf->buffer[i];

        int len = snprintf(line, sizeof(line), 
            "%lu,%d,%d,%d,%.3f,%.2f,%.2f,%d\r\n",
            (unsigned long)p->timestamp_ms,
            p->accel_raw_x,
            p->accel_raw_y,
            p->accel_raw_z,
            p->accel_rms_g,
            p->temperature_c,
            p->humidity_pct,
            p->is_anomaly_detected ? 1 : 0
        );

        if (len > 0 && (written + len) < max_len) {
            strcat(out_csv_str, line);
            written += len;
        } else {
            break; // Trunca se exceder a capacidade
        }
    }

    return written;
}