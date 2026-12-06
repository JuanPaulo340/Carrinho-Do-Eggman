/**
 * @file CarrinhoEggman.c
 * @brief Implementação das funções, interrupções e rotinas da biblioteca CarrinhoEggman.
 * @author Juan Paulo (RA: 240288), Lucas de Farias (RA: 228390) e Pedro Henrique (RA: 240310)
 * @date 2026
 */

#include "CarrinhoEggman.h"

/** @brief Buffer que armazena os bytes do frame recebido via UART. */
volatile uint8_t  buffer_frame[TAMANHO_FRAME] = {0};
/** @brief Índice atual de controle para preenchimento do frame UART. */
volatile uint8_t  indice_frame = 0;
/** @brief Flag indicando que um frame completo e válido foi recebido. */
volatile uint8_t  frame_pronto = 0;

/** @brief Flag de controle para ativar a manobra de giro de 180° padrão. */
volatile uint8_t  giro_180_ativo          = 0;
/** @brief Flag de controle para ativar o giro de 180° isolado. */
volatile uint8_t  giro_180_isolado_ativo  = 0;
/** @brief Contador de ticks para temporizar a duração do giro de 180°. */
volatile uint16_t contador_giro180        = 0;  
/** @brief Contador de ocorrências/vidas perdidas. */
volatile uint8_t  contador_ocorrencias    = 0;  
/** @brief Flag indicando que o sistema foi totalmente travado. */
volatile uint8_t  sistema_travado         = 0;  

/** @brief Limiar de luminosidade do LDR calibrado no início da execução. */
uint16_t limiar_ldr = 0;
/** @brief Contador auxiliar para gerar a base de tempo de 1000ms no Timer2. */
volatile uint8_t contador_1000ms = 0;

/** @brief Valor do eixo X lido do joystick. */
uint8_t valor_x  = 128;
/** @brief Valor do eixo Y lido do joystick. */
uint8_t valor_y  = 128;
/** @brief Valor do botão do joystick. */
uint8_t valor_sw = 0;

/**
 * @brief Inicializa o módulo USART para comunicação serial assíncrona.
 */
void inicializar_usart(void) {
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);
    UBRR0L = (uint8_t)(UBRR_VAL);
    UCSR0B = (1 << RXEN0) | (1 << RXCIE0);   
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  
}

/**
 * @brief Inicializa os pinos e os Timers (Timer0 e Timer1) para controle PWM dos motores.
 */
void inicializar_pwm(void) {
    TCCR0A = (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0B  = 0;

    TCCR1A = (1 << COM1B1) | (1 << WGM10);
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1B  = 0;
}

/**
 * @brief Inicializa o Timer2 para gerar interrupções periódicas de base de tempo.
 */
void inicializar_timer2(void) {
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS22) | (1 << CS21) | (1 << CS20);
    OCR2A  = 249;
    TCNT2  = 0;
    TIMSK2 = (1 << OCIE2A);
}

/**
 * @brief Configura os pinos e registradores do conversor Analógico-Digital (ADC) para o sensor LDR.
 */
void inicializar_adc_ldr(void) {
    DDRC  &= ~(1 << DDC4);
    PORTC |= (1 << PC4);
    ADMUX  = (1 << REFS0) | (1 << MUX2);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

/**
 * @brief Realiza a leitura analógica do sensor LDR conectado ao ADC.
 * @return Retorna o valor digital convertido de 10 bits (0 a 1023).
 */
uint16_t ler_sensor_ldr(void) {
    ADCSRA |= (1 << ADSC);              
    while (ADCSRA & (1 << ADSC));       
    return ADC;                         
}

/**
 * @brief Aplica uma zona morta e remapeia a leitura do joystick para a faixa de PWM.
 * @param leitura Valor bruto de 8 bits lido do eixo do joystick (0 a 255).
 * @return Retorna o valor processado e dimensionado (-255 a 255).
 */
int16_t aplicar_zona_morta(uint8_t leitura) {
    int16_t delta = (int16_t)leitura - 128;
    int16_t delta_abs = (delta < 0) ? -delta : delta;
    
    if (delta_abs <= ZONA_MORTA_JOYSTICK) {
        return 0;
    }
    
    if (delta > 0) {
        return ((delta - ZONA_MORTA_JOYSTICK) * 255) / (127 - ZONA_MORTA_JOYSTICK);
    } else {
        return ((delta + ZONA_MORTA_JOYSTICK) * 255) / (128 - ZONA_MORTA_JOYSTICK);
    }
}

/**
 * @brief Define a velocidade, sentido de rotação e acionamento do motor esquerdo.
 * @param velocidade Valor numérico da velocidade desejada (-255 a 255).
 */
void definir_motor_esquerdo(int16_t velocidade) {
    if (velocidade > PWM_MINIMO_INERCIA) {
        if (velocidade > 255) velocidade = 255;
        PORTD |= (1 << PD7);
        PORTD &= ~(1 << PD1);
        OCR0B = (uint8_t)velocidade;
    } else if (velocidade < -PWM_MINIMO_INERCIA) {
        velocidade = -velocidade;
        if (velocidade > 255) velocidade = 255;
        PORTD &= ~(1 << PD7);
        PORTD |= (1 << PD1);
        OCR0B = (uint8_t)velocidade;
    } else {
        PORTD &= ~((1 << PD7) | (1 << PD1));
        OCR0B = 0;
    }
}

/**
 * @brief Define a velocidade, sentido de rotação e acionamento do motor direito.
 * @param velocidade Valor numérico da velocidade desejada (-255 a 255).
 */
void definir_motor_direito(int16_t velocidade) {
    if (velocidade > PWM_MINIMO_INERCIA) {
        if (velocidade > 255) velocidade = 255;
        PORTB |= (1 << PB3);
        PORTB &= ~(1 << PB4);
        OCR1B = (uint8_t)velocidade;
    } else if (velocidade < -PWM_MINIMO_INERCIA) {
        velocidade = -velocidade;
        if (velocidade > 255) velocidade = 255;
        PORTB &= ~(1 << PB3);
        PORTB |= (1 << PB4);
        OCR1B = (uint8_t)velocidade;
    } else {
        PORTB &= ~((1 << PB3) | (1 << PB4));
        OCR1B = 0;
    }
}

/**
 * @brief Reseta todas as variáveis de estado, contadores, vidas e destrava o sistema.
 */
void reiniciar_sistema(void) {
    contador_ocorrencias    = 0;
    sistema_travado         = 0;
    giro_180_ativo          = 0;
    giro_180_isolado_ativo  = 0;
    contador_giro180        = 0;
    contador_1000ms         = 0;
    indice_frame            = 0;
    frame_pronto            = 0;

    definir_motor_direito(0);
    definir_motor_esquerdo(0);
    PORTC |= (1 << PC3) | (1 << PC2) | (1 << PC1);

    uint8_t lixeira = UDR0;
    (void)lixeira;
    UCSR0B |= (1 << RXEN0) | (1 << RXCIE0);
}

/**
 * @brief Executa a rotina correspondente ao acionamento de uma condição especial (detecção pelo LDR).
 */
void acionar_condicao_especial(void) {
    contador_ocorrencias++;
    UCSR0B &= ~((1 << RXEN0) | (1 << RXCIE0));
    indice_frame = 0;
    frame_pronto = 0;
    PORTB &= ~(1 << PB1);
    contador_1000ms = 0;

    if (contador_ocorrencias == 1) {
        PORTC &= ~(1 << PC1);
        giro_180_ativo = 1;
        contador_giro180 = 0;
        definir_motor_direito(255); 
        definir_motor_esquerdo(-255);
    } else if (contador_ocorrencias == 2) {
        PORTC &= ~(1 << PC2);
        giro_180_ativo = 1;
        contador_giro180 = 0;
        definir_motor_direito(255);
        definir_motor_esquerdo(-255);
    } else if (contador_ocorrencias >= 3) {
        PORTC &= ~(1 << PC3);
        sistema_travado = 1;
        giro_180_ativo  = 0;
        definir_motor_direito(0);
        definir_motor_esquerdo(0);
    }
}

/**
 * @brief Aciona o giro de 180° de forma isolada (solicitado via botão, sem gastar vidas).
 */
void acionar_giro_180_isolado(void) {
    UCSR0B &= ~((1 << RXEN0) | (1 << RXCIE0));
    indice_frame = 0;
    frame_pronto = 0;
    PORTB &= ~(1 << PB1);
    contador_1000ms = 0;

    giro_180_isolado_ativo = 1;
    contador_giro180       = 0;
    definir_motor_direito(255);   
    definir_motor_esquerdo(-255);
}

/**
 * @brief Configura pinos, ADC, PWM, USART, Timer2 e realiza a calibração inicial do LDR.
 */
void setup(void) {
    DDRD |= (1 << DDD7) | (1 << DDD5) | (1 << DDD1);
    DDRB |= (1 << DDB4) | (1 << DDB3) | (1 << DDB2) | (1 << DDB1);

    DDRC  |= (1 << DDC3) | (1 << DDC2) | (1 << DDC1);
    PORTC |= (1 << PC3)  | (1 << PC2)  | (1 << PC1);

    DDRC  &= ~(1 << DDC5);
    PORTC |= (1 << PC5);

    inicializar_adc_ldr();
    long soma_leituras = 0;
    for (int i = 0; i < 20; i++) {
        soma_leituras += ler_sensor_ldr();
    }
    limiar_ldr = (uint16_t)(soma_leituras / 20) + 250;

    inicializar_usart();
    inicializar_pwm();
    inicializar_timer2();
    sei();
}

/**
 * @brief Executa o loop principal de processamento de dados do joystick e controle do carrinho.
 */
void spindash(void) {
    for(;;){
        if (frame_pronto && !giro_180_ativo && !giro_180_isolado_ativo && !sistema_travado) {
            cli();
            valor_x      = (uint8_t)buffer_frame[1];
            valor_y      = (uint8_t)buffer_frame[2];
            valor_sw     = (uint8_t)buffer_frame[3]; 
            frame_pronto = 0;
            sei();

            if (valor_sw == 1) {
                acionar_giro_180_isolado();
            } else {
                int16_t aceleracao = aplicar_zona_morta(valor_y);
                int16_t direcao_cru = aplicar_zona_morta(valor_x);

                int16_t direcao = 0;
                if (direcao_cru > 30) {
                    direcao = direcao_cru - 30;
                } else if (direcao_cru < -30) {
                    direcao = direcao_cru + 30;
                } else {
                    direcao = 0;
                }

                int16_t vel_esq = aceleracao + direcao;
                int16_t vel_dir = aceleracao - direcao;

                definir_motor_esquerdo(vel_esq);
                definir_motor_direito(vel_dir);
            }
        }
    }
}

/**
 * @brief Vetor de interrupção para recepção de dados via UART (RX).
 */
ISR(USART_RX_vect) {
    uint8_t caractere = UDR0;
    if (giro_180_ativo || giro_180_isolado_ativo || sistema_travado) return;

    if (indice_frame == 0) {
        if (caractere == CABECALHO_FRAME) {
            buffer_frame[0] = caractere;
            indice_frame = 1;
        }
    } else {
        buffer_frame[indice_frame++] = caractere;
        if (indice_frame >= TAMANHO_FRAME) {
            indice_frame = 0;
            frame_pronto = 1;
        }
    }
}

/**
 * @brief Vetor de interrupção de comparação do Timer2 para temporizações e leitura do LDR.
 */
ISR(TIMER2_COMPA_vect) {
    static uint8_t botao_reset_pressionado = 0;
    if (!(PINC & (1 << PC5))) {
        if (!botao_reset_pressionado) {
            botao_reset_pressionado = 1;
            reiniciar_sistema();
            return;
        }
    } else {
        botao_reset_pressionado = 0;
    }

    if (sistema_travado) {
        PORTB &= ~(1 << PB1);
        return;
    }

    if (giro_180_ativo) {
        PORTB &= ~(1 << PB1);
        contador_giro180++;

        if (contador_giro180 >= 34) {  
            definir_motor_direito(0);
            definir_motor_esquerdo(0);
            
            if (contador_giro180 >= 346) {
                contador_giro180 = 0;
                giro_180_ativo   = 0;
                uint8_t lixeira = UDR0;
                (void)lixeira;
                UCSR0B |= (1 << RXEN0) | (1 << RXCIE0);
            }
        }
    } 
    else if (giro_180_isolado_ativo) {
        PORTB &= ~(1 << PB1);
        contador_giro180++;

        if (contador_giro180 >= 34) {  
            definir_motor_direito(0);
            definir_motor_esquerdo(0);
            
            if (contador_giro180 >= 40) {  
                contador_giro180       = 0;
                giro_180_isolado_ativo = 0;
                uint8_t lixeira = UDR0;
                (void)lixeira;
                UCSR0B |= (1 << RXEN0) | (1 << RXCIE0); 
            }
        }
    } 
    else {
        uint16_t leitura_atual_ldr = ler_sensor_ldr();
        if (leitura_atual_ldr > limiar_ldr) {
            acionar_condicao_especial();
            return;
        }

        static uint8_t ultimo_indice = 0;
        if (indice_frame > 0 && indice_frame == ultimo_indice) {
            indice_frame = 0;
        }
        ultimo_indice = indice_frame;

        contador_1000ms++;
        if (contador_1000ms >= 62) {  
            contador_1000ms = 0;
            PORTB ^= (1 << PB1);
        }
    }
}
