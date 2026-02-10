#include "bomba.h"
#include <stdbool.h>

#define FALLA_RED 10   // PB10

volatile bool emergencia = false;
estacion_bombeo_t est;

int main(void) {

    bombeo_init();

    // Sensor simulado
    est.nivel_agua = 120;
    est.caudal_estimado = 450;

    // PB10 como floating input
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    GPIOB->CRH &= ~(0xF << ((FALLA_RED % 8) * 4));
    GPIOB->CRH |=  (0x4 << ((FALLA_RED % 8) * 4));

    // PB10 como interrupción externa
    AFIO->EXTICR[2] &= ~(0xF << ((10 % 4) * 4));
    AFIO->EXTICR[2] |=  (0x1 << ((10 % 4) * 4));

    EXTI->IMR  |= (1 << 10);
    EXTI->RTSR |= (1 << 10);
    EXTI->FTSR &= ~(1 << 10);

    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_SetPriority(EXTI15_10_IRQn, 0);

    while (1) {

        if (emergencia) {
            emergencia = false;

            est.bombas_activas = 0;

            GPIOA->BSRR |= (1 << (3 + 16));
            GPIOB->BSRR |= (1 << (8 + 16));
            GPIOC->BSRR |= (1 << (2 + 16));
        } else {
            bombeo_actualizar(&est);
        }
    }
}
    void EXTI15_10_IRQHandler(void) {

    if (EXTI->PR & (1 << 10)) {
        EXTI->PR |= (1 << 10);
        emergencia = true;
    }
}
