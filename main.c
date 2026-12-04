/**
 * @file main.c
 * @brief Arquivo principal do carrinho controlado por joystick e sensor LDR.
 */

#include "CarrinhoEggman.h"

int main(void) {
    // Configura pinos, ADC, PWM, USART, Timer2 e calibração inicial do LDR
    setup(); 

    // Loop principal contínuo
    // Processa os dados da serial, controla os motores e verifica falhas do sensor
    spindash(); 
}