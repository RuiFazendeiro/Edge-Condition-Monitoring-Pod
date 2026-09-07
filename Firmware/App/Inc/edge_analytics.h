#ifndef EDGE_ANALYTICS_H
#define EDGE_ANALYTICS_H

#include "system_types.h"
#include <stdint.h>
#include <stdbool.h>

// Limiares Industriais Padrão (ISO 10816 para vibração em máquinas de média dimensão)
#define VIBRATION_RMS_WARNING_G   1.80f  // Alerta de degradação mecânica
#define VIBRATION_RMS_CRITICAL_G  2.50f  // Risco iminente de colapso de rolamento
#define TEMPERATURE_CRITICAL_C    70.0f  // Sobreaquecimento crítico

// Bits de saúde das tarefas para o Watchdog
#define TASK_HEALTH_SENSOR_BIT   (1U << 0)
#define TASK_HEALTH_CAN_BIT      (1U << 1)
#define TASK_HEALTH_STORAGE_BIT  (1U << 2)
#define TASK_HEALTH_ALL_BITS     (TASK_HEALTH_SENSOR_BIT | TASK_HEALTH_CAN_BIT | TASK_HEALTH_STORAGE_BIT)

typedef struct {
    uint32_t current_mask;
} TaskSupervisor_t;

// API de Analytics & Supervisor
bool Edge_EvaluateCondition(const SensorPayload_t *payload, SystemAlarm_t *out_alarm);
void Supervisor_Init(TaskSupervisor_t *sup);
void Supervisor_ReportHealth(TaskSupervisor_t *sup, uint32_t task_bit);
bool Supervisor_VerifyAndKick(TaskSupervisor_t *sup);

#endif // EDGE_ANALYTICS_H