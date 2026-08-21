#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../App/Inc/system_types.h"
#include "../App/Inc/task_sensor.h"

int main() {
    printf("A iniciar testes de unidade locais...\n");

    // Teste 1: RMS com sinal constante de 1G (16384 LSB em escala +-2g)
    int16_t test_samples[4] = {16384, 16384, 16384, 16384};
    float rms = Process_Vibration_RMS(test_samples, 4);

    printf("RMS calculado: %f G (Esperado: ~1.000000 G)\n", rms);
    assert(fabs(rms - 1.0f) < 0.001f);

    // Teste 2: Payload sizing check
    printf("Tamanho da struct SensorPayload_t: %lu bytes\n", sizeof(SensorPayload_t));

    printf("Todos os testes passaram com sucesso.\n");
    return 0;
}