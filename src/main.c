#include "silo.h"
#include "stdbool.h"
#define sens 0

silo_estado_t silo;

volatile bool emergencia = false;
int main (void){
    //vaslores simulados
    silo.temperatura_nucleo = 285; //285 = 28.5 grados
    silo.humedad_interna = 65; //65%
    silo.nivel_llenado = 80; //80%
    silo.estado_ventilador = 1; //encendido
    //configuracion del sensor
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN; //clock de la interrucpcion
    //sensor -> floating input
    GPIOA->CRL &= ~(0xF << (sens * 4)); // (0xF) setea 
    GPIOA->CRL &= ~(0x4 << (sens * 4));
    //sensor -> interrupcion
    AFIO->EXTICR[0] &= ~(0xF << ((sens % 4) * 4));
    AFIO->EXTICR[0] &= ~(0x0 << ((sens % 4) * 4));
    EXTI->IMR |= (1 << sens);
    EXTI->RTSR |= (1 << sens);
    EXTI->FTSR &= ~(1 << sens);
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_SetPriority(EXTI0_IRQn, 1);
    while (1) {
        if (emergencia){
            emergencia = false;
            silo.estado_ventilador = 0; //apagar ventilador
            silo_reportar(&silo);
        }
    }
    return 0;
}
void EXTI0_IRQHandler(void){
    if (EXTI->PR & (1 << sens)){
        EXTI->PR |= (1 << sens); //limpiar bandera
        emergencia = true;
    }
}
