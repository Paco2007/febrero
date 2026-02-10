#ifndef FABRICA_H
#define FABRICA_H
#include "stm32f103xb.h"
#include <stdint.h>
    typedef struct{
        uint16_t peso_medido; // en kg
        uint8_t velocidad_cinta; // 0% a 100%
        uint16_t contador_descartes; // numero de objetos descartados
        
    } control_calidad_t;
    void calidad_procesar(control_calidad_t* lote);
#endif