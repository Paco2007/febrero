#ifndef SILO_H
#define SILO_H
#include "stm32f103xb.h"
#include <stdint.h>
typedef struct {
     uint8_t nivel_llenado;      // 0-100%
     uint8_t humedad_interna;    // 0-100%
     uint16_t temperatura_nucleo; // 0-100 en temperatura 
     uint8_t estado_ventilador;  // 0: apagado, 1: encendido
} silo_estado_t; 

void silo_reportar(silo_estado_t*silo);

#endif // SILO_H