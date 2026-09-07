#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"
#include "../App/Inc/task_storage.h"
#include "../App/Inc/can_protocol.h"
#include "../App/Inc/edge_analytics.h"
#include "../App/Drivers/Inc/mpu6050.h"
#include "../App/Drivers/Inc/bme280.h"

int main() {
    printf("=== Testes de Unidade: Edge Condition Diagnostics & Watchdog Supervisor ===\n");

    // 1. Testar Diagnóstico Edge: Condição Normal
    SensorPayload_t normal_node = {
        .timestamp_ms = 10000,
        .accel_rms_g = 1.05f,
        .temperature_c = 45.0f
    };
    SystemAlarm_t alarm;
    assert(Edge_EvaluateCondition(&normal_node, &alarm) == false);
    printf("[PASS] Edge Diagnostics: Operação Nominal validada.\n");

    // 2. Testar Diagnóstico Edge: Alarme de Sobreaquecimento
    SensorPayload_t hot_node = {
        .timestamp_ms = 10500,
        .accel_rms_g = 1.05f,
        .temperature_c = 72.4f
    };
    assert(Edge_EvaluateCondition(&hot_node, &alarm) == true);
    assert(alarm.code == ALARM_OVERTEMP);
    assert(alarm.trigger_value > 72.0f);
    printf("[PASS] Edge Diagnostics: Alarme Térmico disparado (%.1f C).\n", alarm.trigger_value);

    // 3. Testar Diagnóstico Edge: Alarme de Vibração Crítica
    SensorPayload_t shaking_node = {
        .timestamp_ms = 11000,
        .accel_rms_g = 2.85f,
        .temperature_c = 45.0f
    };
    assert(Edge_EvaluateCondition(&shaking_node, &alarm) == true);
    assert(alarm.code == ALARM_HIGH_VIBRATION);
    assert(alarm.trigger_value > 2.8f);
    printf("[PASS] Edge Diagnostics: Alarme de Vibração disparado (%.2f G).\n", alarm.trigger_value);

    // 4. Testar Watchdog Supervisor: Cenário de Sucesso (todas as tarefas vivas)
    TaskSupervisor_t sup;
    Supervisor_Init(&sup);
    Supervisor_ReportHealth(&sup, TASK_HEALTH_SENSOR_BIT);
    Supervisor_ReportHealth(&sup, TASK_HEALTH_CAN_BIT);
    Supervisor_ReportHealth(&sup, TASK_HEALTH_STORAGE_BIT);
    assert(Supervisor_VerifyAndKick(&sup) == true);
    assert(sup.current_mask == 0); // Confirma reset da máscara
    printf("[PASS] Supervisor: Kick autorizado com todas as tarefas saudáveis.\n");

    // 5. Testar Watchdog Supervisor: Cenário de Falha (Storage task encravou no SPI)
    Supervisor_ReportHealth(&sup, TASK_HEALTH_SENSOR_BIT);
    Supervisor_ReportHealth(&sup, TASK_HEALTH_CAN_BIT);
    // TASK_HEALTH_STORAGE_BIT em falta
    assert(Supervisor_VerifyAndKick(&sup) == false);
    printf("[PASS] Supervisor: Kick bloqueado com sucesso devido a falha simulada de tarefa.\n");

    printf("Todos os testes passaram com sucesso.\n");
    return 0;
}