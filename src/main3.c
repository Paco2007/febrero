#include "fabrica.h"
#include <stdbool.h>
#define DEFECTUOSA 1 //PA1
volatile bool defecto= false; //bandera de defecto
control_calidad_t control; //estructura de control

int main(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; //clock de gpioa
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN; //clock de la interrucpcion
    //PA1 hoasting iput
    GPIOA ->CRL &= ~(0xF << (DEFECTUOSA * 4)); // (0xF) setea
    GPIOA ->CRL |= (0x4 << (DEFECTUOSA * 4));
    //PA1 interrupcion
    AFIO ->EXTICR[0] &= ~(0xF << (DEFECTUOSA % 4)*4); //limpia
    AFIO ->EXTICR[0] |= (0x4 << (DEFECTUOSA % 4)*4); //setea
    EXTI ->IMR |= (1 << DEFECTUOSA); //habilita interrupcion
    EXTI ->RTSR |= (1 << DEFECTUOSA); //flanco de subida
    EXTI ->FTSR &= ~(1 << DEFECTUOSA); //flanco de bajada
    NVIC_EnableIRQ(EXTI0_IRQn); //habilita en nvic
    NVIC_SetPriority(EXTI0_IRQn, 0); //prioridad alta
    //valores simulados
    control.peso_medido = 510;
    control.velocidad_cinta = 80;
    control.contador_descartes = 0;
    while (1)
    {
        if (defecto){ //si hay defecto
            defecto = false; //limpia bandera
            control.contador_descartes ++; //incrementa contador
            control.velocidad_cinta = 0; //detiene cinta
            calidad_procesar(&control); //procesa lote 
            delay_ms(1000);
            control.velocidad_cinta = 80; //reanuda cinta
        }
        calidad_procesar(&control); //procesa lote
    }
    return 0;
}
void EXTI1_IRQHandler(void){
    if (EXTI ->PR & (1 << DEFECTUOSA)){ //verifica bandera
        EXTI ->PR |= (1 << DEFECTUOSA); //limpiar bandera
        defecto = true; //setea bandera de defecto
    }
 }