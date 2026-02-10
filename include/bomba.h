#ifndef BOMBEO_H
#define BOMBEO_H
#include "stm32f103xb.h"
#include <stdint.h>

typedef struct {
    uint16_t nivel_agua;        // cm
    uint8_t  bombas_activas;    // bits 0,1,2 -> bombas
    uint16_t caudal_estimado;   // litros/min
} estacion_bombeo_t;

void bombeo_init(void);
void bombeo_actualizar(estacion_bombeo_t *est);

#endif // BOMBEO_H
