/**
 * @file CarrinhoEggman.h
 * @brief Arquivo de cabeçalho da biblioteca CarrinhoEggman para controle AVR (ATmega328P).
 * @details Contém as definições de macros, protótipos de funções e declarações de variáveis 
 *          globais compartilhadas para controle de motores, joystick, comunicação serial e sensor LDR.
 * @author Juan Paulo (RA: 240288), Lucas de Farias (RA: 228390) e Pedro Henrique (RA: 240310)
 * @date 2026
 */

#ifndef CARRINHO_EGGMAN_H
#define CARRINHO_EGGMAN_H

/** @brief Frequência do clock do microcontrolador (16 MHz). */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>

/** @brief Velocidade de comunicação serial (Baud Rate). */
#define BAUD 2400
/** @brief Valor calculado para o registrador UBRR da USART. */
#define UBRR_VAL ((F_CPU / 16 / BAUD) - 1)
/** @brief Byte de cabeçalho para validação do pacote de dados recebido via UART. */
#define CABECALHO_FRAME 0xAA
/** @brief Tamanho total de bytes de cada frame de dados recebido. */
#define TAMANHO_FRAME 4

/** @brief Zona morta do joystick para evitar comandos acidentais com o stick centralizado. */
#define ZONA_MORTA_JOYSTICK 20   
/** @brief Valor mínimo de PWM necessário para vencer a inércia mecânica dos motores. */
#define PWM_MINIMO_INERCIA  35   

/** @brief Buffer que armazena os bytes do frame recebido via UART. */
extern volatile uint8_t  buffer_frame[TAMANHO_FRAME];
/** @brief Índice atual de controle para preenchimento do frame UART. */
extern volatile uint8_t  indice_frame;
/** @brief Flag indicando que um frame completo e válido foi recebido. */
extern volatile uint8_t  frame_pronto;

/** @brief Flag de controle para ativar a manobra de giro de 180° padrão (com perda de vida). */
extern volatile uint8_t  giro_180_ativo;
/** @brief Flag de controle para ativar o giro de 180° isolado (via botão, sem gastar vidas). */
extern volatile uint8_t  giro_180_isolado_ativo;
/** @brief Contador de ticks para temporizar a duração do giro de 180°. */
extern volatile uint16_t contador_giro180;  
/** @brief Contador de ocorrências/vidas perdidas (controla os LEDs em PC1, PC2 e PC3). */
extern volatile uint8_t  contador_ocorrencias;  
/** @brief Flag indicando que o sistema foi totalmente travado após esgotar as ocorrências. */
extern volatile uint8_t  sistema_travado;  

/** @brief Limiar de luminosidade do sensor LDR calibrado no início da execução. */
extern uint16_t limiar_ldr;
/** @brief Contador auxiliar para gerar a base de tempo de 1000ms (1 segundo) no Timer2. */
extern volatile uint8_t contador_1000ms;

/** @brief Valor do eixo X lido do joystick (padrão centralizado em 128). */
extern uint8_t valor_x;
/** @brief Valor do eixo Y lido do joystick (padrão centralizado em 128). */
extern uint8_t valor_y;
/** @brief Valor do botão (Switch) do joystick. */
extern uint8_t valor_sw;

/**
 * @brief Inicializa o módulo USART para comunicação serial assíncrona.
 */
void inicializar_usart(void);

/**
 * @brief Inicializa os pinos e os Timers (Timer0 e Timer1) para controle PWM dos motores.
 */
void inicializar_pwm(void);

/**
 * @brief Inicializa o Timer2 para gerar interrupções periódicas de base de tempo.
 */
void inicializar_timer2(void);

/**
 * @brief Configura os pinos e registradores do conversor Analógico-Digital (ADC) para o sensor LDR.
 */
void inicializar_adc_ldr(void);

/**
 * @brief Realiza a leitura analógica do sensor LDR conectado ao ADC.
 * @return Retorna o valor digital convertido de 10 bits (0 a 1023).
 */
uint16_t ler_sensor_ldr(void);

/**
 * @brief Aplica uma zona morta e remapeia a leitura do joystick para a faixa de PWM.
 * @param leitura Valor bruto de 8 bits lido do eixo do joystick (0 a 255).
 * @return Retorna o valor processado e dimensionado (-255 a 255).
 */
int16_t aplicar_zona_morta(uint8_t leitura);

/**
 * @brief Define a velocidade, sentido de rotação e acionamento do motor esquerdo.
 * @param velocidade Valor numérico da velocidade desejada (-255 a 255).
 */
void definir_motor_esquerdo(int16_t velocidade);

/**
 * @brief Define a velocidade, sentido de rotação e acionamento do motor direito.
 * @param velocidade Valor numérico da velocidade desejada (-255 a 255).
 */
void definir_motor_direito(int16_t velocidade);

/**
 * @brief Reseta todas as variáveis de estado, contadores, vidas e destrava o sistema.
 */
void reiniciar_sistema(void);

/**
 * @brief Executa a rotina correspondente ao acionamento de uma condição especial (detecção pelo LDR).
 */
void acionar_condicao_especial(void);

/**
 * @brief Aciona o giro de 180° de forma isolada (solicitado via botão, sem gastar vidas).
 */
void acionar_giro_180_isolado(void);

/**
 * @brief Configura pinos, ADC, PWM, USART, Timer2 e realiza a calibração inicial do LDR.
 */
void setup(void);

/**
 * @brief Executa o loop principal de processamento de dados do joystick e controle do carrinho.
 */
void spindash(void);

#endif
