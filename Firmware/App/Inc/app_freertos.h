#ifndef APP_FREERTOS_H
#define APP_FREERTOS_H

#include "system_types.h"
#include "can_protocol.h"
#include <stdbool.h>

// Definições de Capacidade das Filas (CMSIS-RTOS / FreeRTOS)
#define TELEMETRY_QUEUE_LEN   16
#define STORAGE_QUEUE_LEN     16
#define ALARM_QUEUE_LEN        8

// API de Inicialização das Tarefas do Sistema
void App_RTOS_Init(void);

// Declarações das funções de entrada das Tasks
void App_Task_SensorAcq(void *argument);
void App_Task_CANManager(void *argument);
void App_Task_Storage(void *argument);
void App_Task_Supervisor(void *argument);

#endif // APP_FREERTOS_H