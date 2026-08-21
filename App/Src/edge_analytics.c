#include "edge_analytics.h"

bool Edge_EvaluateCondition(const SensorPayload_t *payload, SystemAlarm_t *out_alarm) {
    if (payload == 0 || out_alarm == 0) return false;

    // Prioridade 1: Sobreaquecimento térmico
    if (payload->temperature_c >= TEMPERATURE_CRITICAL_C) {
        out_alarm->timestamp_ms = payload->timestamp_ms;
        out_alarm->code = ALARM_OVERTEMP;
        out_alarm->trigger_value = payload->temperature_c;
        return true;
    }

    // Prioridade 2: Vibração mecânica anómala (RMS)
    if (payload->accel_rms_g >= VIBRATION_RMS_CRITICAL_G) {
        out_alarm->timestamp_ms = payload->timestamp_ms;
        out_alarm->code = ALARM_HIGH_VIBRATION;
        out_alarm->trigger_value = payload->accel_rms_g;
        return true;
    }

    return false;
}

void Supervisor_Init(TaskSupervisor_t *sup) {
    if (sup == 0) return;
    sup->current_mask = 0;
}

void Supervisor_ReportHealth(TaskSupervisor_t *sup, uint32_t task_bit) {
    if (sup == 0) return;
    sup->current_mask |= task_bit;
}

bool Supervisor_VerifyAndKick(TaskSupervisor_t *sup) {
    if (sup == 0) return false;

    // Verifica se todas as tasks reportaram atividade
    if ((sup->current_mask & TASK_HEALTH_ALL_BITS) == TASK_HEALTH_ALL_BITS) {
        // Limpa a máscara para o próximo ciclo de monitorização
        sup->current_mask = 0;
        return true; // Autorizado a alimentar o IWDG de hardware
    }

    // Uma ou mais tasks encravaram: não limpa nem autoriza o kick
    return false;
}