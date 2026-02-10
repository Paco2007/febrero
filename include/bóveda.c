#include "bóveda.h"
#define ADDR 0xA2

void seguridad_audit(acceso_boveda_t * log){

    i2c_transmit(ADDR, & log -> id_usuario, 2); // enviar id usuario
    i2c_transmit(ADDR, & log -> nivel_seguridad, 1); // enviar nivel seguridad
    i2c_transmit(ADDR, & log -> intento_fallido, 1); // enviar intento fallido
    i2c_transmit(ADDR, & log -> estado_puerta, 1); // enviar estado puerta
}