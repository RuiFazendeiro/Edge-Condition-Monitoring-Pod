#include "app_freertos.h"
#include "task_sensor.h"
#include "task_storage.h"
#include "edge_analytics.h"
#include "mpu6050.h"
#include "bme280.h"
#include <string.h>

// Instâncias Globais do Sistema
static TaskSupervisor_t g_system_supervisor;
static StorageBuffer_t  g_storage_buffer;

void App_RTOS_Init(void) {
    Supervisor_Init(&g_system_supervisor);
    Storage_InitBuffer(&g_storage_buffer);
}

// 1. Tarefa de Aquisição e Processamento Edge (Amostragem Rápida)
void App_Task_SensorAcq(void *argument) {
    (void)argument;
    // Em produção: vTaskDelayUntil para fixar o jitter a < 1ms
    
    // Registo de presença para o Watchdog
    Supervisor_ReportHealth(&g_system_supervisor, TASK_HEALTH_SENSOR_BIT);
}

// 2. Tarefa do Barramento CAN (Prioritária)
void App_Task_CANManager(void *argument) {
    (void)argument;
    
    // Reportar presença
    Supervisor_ReportHealth(&g_system_supervisor, TASK_HEALTH_CAN_BIT);
}

// 3. Tarefa de Logging Local (SD Card / FatFs em Rajada)
void App_Task_Storage(void *argument) {
    (void)argument;
    
    // Reportar presença
    Supervisor_ReportHealth(&g_system_supervisor, TASK_HEALTH_STORAGE_BIT);
}

// 4. Tarefa Supervisora de Baixo Consumo e Watchdog (Prioridade Idle / Baixa)
void App_Task_Supervisor(void *argument) {
    (void)argument;
    
    // Se todas as tarefas reportaram atividade no ciclo:
    if (Supervisor_VerifyAndKick(&g_system_supervisor)) {
        // Chuta o cão de hardware (ex: HAL_IWDG_Refresh(&hiwdg))
    } else {
        // Deixa o hardware IWDG expirar para forçar um reset limpo do microcontrolador
    }
}