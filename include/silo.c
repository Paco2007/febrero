#include "silo.h"
#define ADDR 0x4A 

void silo_reportar(silo_estado_t*silo) {
    i2c_transmit(ADDR, & silo -> nivel_llenado,1); // enviar nivel llenado
    i2c_transmit(ADDR, & silo -> humedad_interna,1); // enviar humedad interna
    i2c_transmit(ADDR, & silo -> temperatura_nucleo,2); // enviar temperatura nucleo
    i2c_transmit(ADDR, & silo -> estado_ventilador,1); // enviar estado ventilador
}
