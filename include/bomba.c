#include "bomba.h"

void bombeo_init(void) {

    // Habilitar clocks
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    // PA3 salida (Bomba 1)
    GPIOA->CRL &= ~(0xF << (3 * 4));
    GPIOA->CRL |=  (0x1 << (3 * 4));

    // PB8 salida (Bomba 2)
    GPIOB->CRH &= ~(0xF << ((8 % 8) * 4));
    GPIOB->CRH |=  (0x1 << ((8 % 8) * 4));

    // PC2 salida (Bomba 3)
    GPIOC->CRL &= ~(0xF << (2 * 4));
    GPIOC->CRL |=  (0x1 << (2 * 4));
}

void bombeo_actualizar(estacion_bombeo_t *est) {

    est->bombas_activas = 0;

    if (est->nivel_agua > 50) {
        est->bombas_activas |= (1 << 0);
    }

    if (est->nivel_agua > 100) {
        est->bombas_activas |= (1 << 1);
    }

    if (est->nivel_agua > 150) {
        est->bombas_activas |= (1 << 2);
    }

    // Bomba 1 - PA3
    if (est->bombas_activas & (1 << 0)) {
        GPIOA->BSRR |= (1 << 3);
    } else {
        GPIOA->BSRR |= (1 << (3 + 16));
    }

    // Bomba 2 - PB8
    if (est->bombas_activas & (1 << 1)) {
        GPIOB->BSRR |= (1 << 8);
    } else {
        GPIOB->BSRR |= (1 << (8 + 16));
    }

    // Bomba 3 - PC2
    if (est->bombas_activas & (1 << 2)) {
        GPIOC->BSRR |= (1 << 2);
    } else {
        GPIOC->BSRR |= (1 << (2 + 16));
    }
}
