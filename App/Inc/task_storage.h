#ifndef TASK_STORAGE_H
#define TASK_STORAGE_H

#include "system_types.h"
#include <stdbool.h>

#define STORAGE_BUFFER_CAPACITY 8 // Agrupa 8 registos antes de gravar (~256 bytes formatados)

typedef struct {
    SensorPayload_t buffer[STORAGE_BUFFER_CAPACITY];
    uint16_t count;
} StorageBuffer_t;

// API do Storage Engine
void Storage_InitBuffer(StorageBuffer_t *buf);
bool Storage_PushSample(StorageBuffer_t *buf, const SensorPayload_t *sample, bool *out_should_flush);
uint16_t Storage_FormatCSV(const StorageBuffer_t *buf, char *out_csv_str, uint16_t max_len);

#endif // TASK_STORAGE_H