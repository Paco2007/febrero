#ifndef BOVEDA_H
#define BOVEDA_H
#include "stm32f103xb.h"
#include <stdint.h>

typedef struct{
    uint16_t id_usuario;   
    uint8_t nivel_seguridad; // 1-5
    uint8_t intento_fallido; // contador de intentos fallidos
    uint8_t estado_puerta; // 0: cerrada, 1: abierta
} acceso_boveda_t;
    void seguridad_audit(acceso_boveda_t * log);
#endif