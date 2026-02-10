#include "fabrica.h"
#include "delay.h"
#define ADDR 0x20;

void calidad_procesar(control_calidad_t* lote) {
    // Enviar peso medido (2 bytes)
    i2c_transmit(ADDR, &lote ->peso_medido, 2);
    delay_ms(10);
    // Enviar velocidad de la cinta (1 byte)
    i2c_transmit(ADDR, &lote->velocidad_cinta, 1);
    delay_ms(10);
    // Enviar contador de descartes (2 bytes)
    i2c_transmit(ADDR, &lote->contador_descartes, 2);
    delay_ms(10);
}
