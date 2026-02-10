#include "bóveda.h"
#include <stdbool.h>
#define PANICO 13 //PC13
volatile bool panico = false;
acceso_boveda_t acceso;

int main (void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; //clock de gpia
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN; //clock de i2c2

    GPIOA->CRL &= ~(0xF << (0 * 4)); // Limpia los bits del pin 0
    GPIOA->CRL |=  (0x4 << (0 * 4)); // Configura como entrada flotante
    while (1)
    {
        if (GPIOA->IDR & (1 << PANICO)){
            acceso.id_usuario = 1234;
            acceso.nivel_seguridad = 5;
            acceso.intento_fallido = 3;
            acceso.estado_puerta = 0;
            seguridad_audit(&acceso);
        }
    }
    
}