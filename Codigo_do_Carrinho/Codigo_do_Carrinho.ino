/**
 * @file Codigo_do_Carrinho.ino
 * @brief Código de controle de motores, joystick, LDR e comunicação UART para AVR.
 * @author Juan Paulo (RA: 240288), Lucas de Farias (RA: 228390) e Pedro Henrique (RA: 240310)
 * @date 2026
 */

/** @brief Frequência do clock do microcontrolador (16 MHz). */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>

/** @brief Velocidade de comunicação serial (Baud Rate). */
#define BAUD 2400
/** @brief Valor calculado para o registrador UBRR da UART. */
#define UBRR_VAL ((F_CPU / 16 / BAUD) - 1)  // 415
/** @brief Byte de cabeçalho para validação do pacote de dados recebido. */
#define CABECALHO_FRAME 0xAA
/** @brief Tamanho total de bytes de cada frame recebido. */
#define TAMANHO_FRAME 4

/** @brief Zona morta do joystick para evitar comandos acidentais com o stick centralizado. */
#define ZONA_MORTA_JOYSTICK 20   
/** @brief Valor mínimo de PWM necessário para vencer a inércia mecânica dos motores. */
#define PWM_MINIMO_INERCIA  35   

/** @brief Buffer que armazena os bytes do frame recebido via UART. */
volatile uint8_t buffer_frame[TAMANHO_FRAME] = {0};
/** @brief Índice atual de controle para preenchimento do frame UART. */
volatile uint8_t indice_frame = 0;
/** @brief Flag indicando que um frame completo e válido foi recebido. */
volatile uint8_t frame_pronto = 0;

/** @brief Flag de controle para ativar a manobra de giro de 180° padrão. */
volatile uint8_t  giro_180_ativo          = 0;
/** @brief Flag de controle para ativar o giro de 180° isolado (via botão do ESP32). */
volatile uint8_t  giro_180_isolado_ativo  = 0;
/** @brief Contador de ticks para temporizar a duração do giro de 180°. */
volatile uint16_t contador_giro180        = 0;  
/** @brief Contador de ocorrências/vidas perdidas (controla LEDs em PC1, PC2 e PC3). */
volatile uint8_t  contador_ocorrencias    = 0;  
/** @brief Flag indicando que o sistema foi totalmente travado após esgotar as ocorrências. */
volatile uint8_t  sistema_travado         = 0;  

/** @brief Limiar de luminosidade do LDR calibrado no início da execução. */
uint16_t limiar_ldr = 0;

/** @brief Contador auxiliar para gerar a base de tempo de 1000ms (1 segundo) no Timer2. */
volatile uint8_t contador_1000ms = 0;

/** @brief Valor do eixo X lido do joystick (padrão centralizado em 128). */
uint8_t valor_x  = 128;
/** @brief Valor do eixo Y lido do joystick (padrão centralizado em 128). */
uint8_t valor_y  = 128;
/** @brief Valor do botão (Switch) do joystick. */
uint8_t valor_sw = 0;

/**
 * @brief Inicializa o módulo USART para comunicação serial assíncrona.
 */
void inicializar_usart(void) {
    /** @brief Configura os registradores UBRR0H e UBRR0L com o valor de baud rate. */
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);
    UBRR0L = (uint8_t)(UBRR_VAL);
    /** @brief Habilita a recepção via UART e a interrupção de recepção completa. */
    UCSR0B = (1 << RXEN0) | (1 << RXCIE0);   
    /** @brief Configura o formato do frame: 8 bits de dados, sem paridade, 1 stop bit. */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  
}

/**
 * @brief Inicializa os pinos e os Timers (Timer0 e Timer1) para controle PWM dos motores.
 */
void inicializar_pwm(void) {
    /** @brief Configura o Timer0 para modo Fast PWM e saída no canal B (OCR0B). */
    TCCR0A = (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    /** @brief Define o prescaler do Timer0 para 64. */
    TCCR0B = (1 << CS01) | (1 << CS00);
    /** @brief Zera inicialmente o ciclo de trabalho (Duty Cycle) do motor esquerdo. */
    OCR0B  = 0;

    /** @brief Configura o Timer1 para modo Fast PWM de 8 bits e saída no canal B (OCR1B). */
    TCCR1A = (1 << COM1B1) | (1 << WGM10);
    /** @brief Configura o prescaler do Timer1 para 64. */
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    /** @brief Zera inicialmente o ciclo de trabalho (Duty Cycle) do motor direito. */
    OCR1B  = 0;
}

/**
 * @brief Inicializa o Timer2 para gerar interrupções periódicas de base de tempo.
 */
void inicializar_timer2(void) {
    /** @brief Configura o Timer2 no modo CTC (Clear Timer on Compare Match). */
    TCCR2A = (1 << WGM21);
    /** @brief Configura o prescaler do Timer2 para 1024. */
    TCCR2B = (1 << CS22) | (1 << CS21) | (1 << CS20);
    /** @brief Define o valor de comparação para estipular o intervalo da interrupção. */
    OCR2A  = 249;
    /** @brief Zera o registrador de contagem do Timer2. */
    TCNT2  = 0;
    /** @brief Habilita a interrupção por comparação A do Timer2. */
    TIMSK2 = (1 << OCIE2A);
}

/**
 * @brief Configura os pinos e registradores do conversor Analógico-Digital (ADC) para o sensor LDR.
 */
void inicializar_adc_ldr(void) {
    /** @brief Configura o pino PC4 como entrada (DDRC4 = 0). */
    DDRC  &= ~(1 << DDC4);
    /** @brief Ativa o resistor de pull-up interno no pino PC4. */
    PORTC |= (1 << PC4);
    /** @brief Configura a referência de tensão para AVCC e seleciona o canal ADC4 (MUX2). */
    ADMUX  = (1 << REFS0) | (1 << MUX2);
    /** @brief Habilita o ADC e define o fator de divisão (prescaler) do clock do ADC para 128. */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

/**
 * @brief Realiza a leitura analógica do sensor LDR conectado ao ADC.
 * @return Retorna o valor digital convertido de 10 bits (0 a 1023).
 */
uint16_t ler_sensor_ldr(void) {
    /** @brief Inicia uma nova conversão analógico-digital (ADSC). */
    ADCSRA |= (1 << ADSC);              
    /** @brief Aguarda o término da conversão verificando se a flag ADSC retornou a zero. */
    while (ADCSRA & (1 << ADSC));       
    /** @brief Retorna o valor contido no registrador de dados do ADC. */
    return ADC;                         
}

/**
 * @brief Aplica uma zona morta e remapeia a leitura do joystick para a faixa de PWM.
 * @param leitura Valor bruto de 8 bits lido do eixo do joystick (0 a 255).
 * @return Retorna o valor processado e dimensionado (-255 a 255).
 */
int16_t aplicar_zona_morta(uint8_t leitura) {
    /** @brief Calcula o deslocamento em relação ao ponto central (128). */
    int16_t delta = (int16_t)leitura - 128;
    /** @brief Obtém o valor absoluto do deslocamento. */
    int16_t delta_abs = (delta < 0) ? -delta : delta;
    
    /** @brief Verifica se o movimento está dentro da zona morta configurada. */
    if (delta_abs <= ZONA_MORTA_JOYSTICK) {
        return 0;
    }
    
    /** @brief Mapeia linearmente a faixa restante para a escala de velocidade de 0 a 255. */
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
    /** @brief Verifica se a velocidade positiva supera o limiar mínimo de inércia. */
    if (velocidade > PWM_MINIMO_INERCIA) {
        /** @brief Limita o valor máximo da velocidade em 255. */
        if (velocidade > 255) velocidade = 255;
        /** @brief Define o sentido de rotação para frente no motor esquerdo. */
        PORTD |= (1 << PD7);
        PORTD &= ~(1 << PD1);
        /** @brief Aplica o valor de PWM no registrador OCR0B. */
        OCR0B = (uint8_t)velocidade;
    /** @brief Verifica se a velocidade negativa supera o limiar mínimo de inércia. */
    } else if (velocidade < -PWM_MINIMO_INERCIA) {
        /** @brief Converte o valor negativo para positivo para definir o módulo do PWM. */
        velocidade = -velocidade;
        /** @brief Limita o valor máximo da velocidade em 255. */
        if (velocidade > 255) velocidade = 255;
        /** @brief Define o sentido de rotação para trás no motor esquerdo. */
        PORTD &= ~(1 << PD7);
        PORTD |= (1 << PD1);
        /** @brief Aplica o valor de PWM no registrador OCR0B. */
        OCR0B = (uint8_t)velocidade;
    } else {
        /** @brief Desliga os pinos de direção e zera o PWM se estiver na zona morta. */
        PORTD &= ~((1 << PD7) | (1 << PD1));
        OCR0B = 0;
    }
}

/**
 * @brief Define a velocidade, sentido de rotação e acionamento do motor direito.
 * @param velocidade Valor numérico da velocidade desejada (-255 a 255).
 */
void definir_motor_direito(int16_t velocidade) {
    /** @brief Verifica se a velocidade positiva supera o limiar mínimo de inércia. */
    if (velocidade > PWM_MINIMO_INERCIA) {
        /** @brief Limita o valor máximo da velocidade em 255. */
        if (velocidade > 255) velocidade = 255;
        /** @brief Define o sentido de rotação para frente no motor direito. */
        PORTB |= (1 << PB3);
        PORTB &= ~(1 << PB4);
        /** @brief Aplica o valor de PWM no registrador OCR1B. */
        OCR1B = (uint8_t)velocidade;
    /** @brief Verifica se a velocidade negativa supera o limiar mínimo de inércia. */
    } else if (velocidade < -PWM_MINIMO_INERCIA) {
        /** @brief Converte o valor negativo para positivo para definir o módulo do PWM. */
        velocidade = -velocidade;
        /** @brief Limita o valor máximo da velocidade em 255. */
        if (velocidade > 255) velocidade = 255;
        /** @brief Define o sentido de rotação para trás no motor direito. */
        PORTB &= ~(1 << PB3);
        PORTB |= (1 << PB4);
        /** @brief Aplica o valor de PWM no registrador OCR1B. */
        OCR1B = (uint8_t)velocidade;
    } else {
        /** @brief Desliga os pinos de direção e zera o PWM se estiver na zona morta. */
        PORTB &= ~((1 << PB3) | (1 << PB4));
        OCR1B = 0;
    }
}

/**
 * @brief Reseta todas as variáveis de estado, contadores, vidas e destrava o sistema.
 */
void reiniciar_sistema(void) {
    /** @brief Reinicia o contador de ocorrências/vidas. */
    contador_ocorrencias    = 0;
    /** @brief Remove o estado de travamento do sistema. */
    sistema_travado         = 0;
    /** @brief Desativa o flag de giro de 180° padrão. */
    giro_180_ativo          = 0;
    /** @brief Desativa o flag de giro de 180° isolado. */
    giro_180_isolado_ativo  = 0;
    /** @brief Zera o contador interno de tempo do giro. */
    contador_giro180        = 0;
    /** @brief Zera o contador de base de tempo de 1000ms. */
    contador_1000ms         = 0;
    /** @brief Reseta o índice de leitura do frame UART. */
    indice_frame            = 0;
    /** @brief Reseta a flag de frame pronto. */
    frame_pronto            = 0;

    /** @brief Para completamente o motor direito. */
    definir_motor_direito(0);
    /** @brief Para completamente o motor esquerdo. */
    definir_motor_esquerdo(0);
    /** @brief Restaura o estado lógico alto nos pinos dos LEDs indicadores de vidas (PC1, PC2, PC3). */
    PORTC |= (1 << PC3) | (1 << PC2) | (1 << PC1);

    /** @brief Realiza a leitura do registrador UDR0 para limpar eventuais dados residuais no buffer serial. */
    uint8_t lixeira = UDR0;
    (void)lixeira;
    /** @brief Reabilita a recepção via UART e a respectiva interrupção. */
    UCSR0B |= (1 << RXEN0) | (1 << RXCIE0);
}

/**
 * @brief Executa a rotina correspondente ao acionamento de uma condição especial (ex: detecção pelo LDR).
 */
void acionar_condicao_especial(void) {
    /** @brief Incrementa o número de ocorrências/penalidades registradas. */
    contador_ocorrencias++;
    /** @brief Desabilita temporariamente a recepção UART para priorizar a manobra. */
    UCSR0B &= ~((1 << RXEN0) | (1 << RXCIE0));
    /** @brief Reseta o índice de recebimento de frames. */
    indice_frame = 0;
    /** @brief Reseta a flag de frame pronto. */
    frame_pronto = 0;
    /** @brief Desliga o pino PB1 (LED de status). */
    PORTB &= ~(1 << PB1);
    /** @brief Zera o contador de base de tempo. */
    contador_1000ms = 0;

    /** @brief Verifica se é a primeira ocorrência registrada. */
    if (contador_ocorrencias == 1) {
        /** @brief Apaga o LED indicador correspondente à primeira vida (PC1). */
        PORTC &= ~(1 << PC1);
        /** @brief Ativa o flag para iniciar o giro de 180°. */
        giro_180_ativo = 1;
        /** @brief Zera o contador de tempo da manobra de giro. */
        contador_giro180 = 0;
        /** @brief Aplica velocidade máxima para frente no motor direito. */
        definir_motor_direito(255); 
        /** @brief Aplica velocidade máxima para trás no motor esquerdo (pivô/giro no lugar). */
        definir_motor_esquerdo(-255);
    /** @brief Verifica se é a segunda ocorrência registrada. */
    } else if (contador_ocorrencias == 2) {
        /** @brief Apaga o LED indicador correspondente à segunda vida (PC2). */
        PORTC &= ~(1 << PC2);
        /** @brief Ativa o flag para iniciar o giro de 180°. */
        giro_180_ativo = 1;
        /** @brief Zera o contador de tempo da manobra de giro. */
        contador_giro180 = 0;
        /** @brief Aplica velocidade máxima para frente no motor direito. */
        definir_motor_direito(255);
        /** @brief Aplica velocidade máxima para trás no motor esquerdo. */
        definir_motor_esquerdo(-255);
    /** @brief Acionado caso atinja ou ultrapasse 3 ocorrências (esgotamento total de vidas). */
    } else if (contador_ocorrencias >= 3) {
        /** @brief Apaga o LED indicador da terceira vida (PC3). */
        PORTC &= ~(1 << PC3);
        /** @brief Trava o sistema completamente. */
        sistema_travado = 1;
        /** @brief Garante que o giro de 180° permaneça desativado. */
        giro_180_ativo  = 0;
        /** @brief Para o motor direito. */
        definir_motor_direito(0);
        /** @brief Para o motor esquerdo. */
        definir_motor_esquerdo(0);
    }
}

/**
 * @brief Aciona o giro de 180° de forma isolada (solicitado externamente, sem gastar vidas).
 */
void acionar_giro_180_isolado(void) {
    /** @brief Desabilita temporariamente a interrupção e recepção UART. */
    UCSR0B &= ~((1 << RXEN0) | (1 << RXCIE0));
    /** @brief Reseta o índice de controle do frame. */
    indice_frame = 0;
    /** @brief Limpa a flag de frame pronto. */
    frame_pronto = 0;
    /** @brief Desliga o pino PB1. */
    PORTB &= ~(1 << PB1);
    /** @brief Zera o contador de base de tempo. */
    contador_1000ms = 0;

    /** @brief Ativa o flag específico para o giro isolado. */
    giro_180_isolado_ativo = 1;
    /** @brief Zera o contador de ticks do giro. */
    contador_giro180       = 0;
    /** @brief Gira o motor direito para frente em velocidade máxima. */
    definir_motor_direito(255);   
    /** @brief Gira o motor esquerdo para trás em velocidade máxima. */
    definir_motor_esquerdo(-255);
}

/**
 * @brief Vetor de interrupção para recepção de dados via UART (RX).
 */
ISR(USART_RX_vect) {
    /** @brief Lê o caractere recebido diretamente do registrador de dados da UART. */
    uint8_t caractere = UDR0;
    /** @brief Ignora o byte recebido caso o robô esteja executando giros ou esteja travado. */
    if (giro_180_ativo || giro_180_isolado_ativo || sistema_travado) return;

    /** @brief Verifica se é o início de um novo frame de dados. */
    if (indice_frame == 0) {
        /** @brief Valida se o byte recebido corresponde ao cabeçalho esperado. */
        if (caractere == CABECALHO_FRAME) {
            buffer_frame[0] = caractere;
            indice_frame = 1;
        }
    } else {
        /** @brief Armazena os bytes subsequentes no buffer e incrementa o índice. */
        buffer_frame[indice_frame++] = caractere;
        /** @brief Verifica se o frame completou o tamanho total estipulado. */
        if (indice_frame >= TAMANHO_FRAME) {
            indice_frame = 0;
            frame_pronto = 1;
        }
    }
}

/**
 * @brief Vetor de interrupção de comparação do Timer2 (executado periodicamente).
 */
ISR(TIMER2_COMPA_vect) {
    /** @brief Variável estática para controle de debounce do botão de reset físico. */
    static uint8_t botao_reset_pressionado = 0;
    /** @brief Verifica se o botão de reset (conectado a PC5) foi pressionado (nível baixo). */
    if (!(PINC & (1 << PC5))) {
        if (!botao_reset_pressionado) {
            botao_reset_pressionado = 1;
            /** @brief Aciona a função de reinicialização total do sistema. */
            reiniciar_sistema();
            return;
        }
    } else {
        /** @brief Reseta o estado do botão caso tenha sido solto. */
        botao_reset_pressionado = 0;
    }

    /** @brief Interrompe o fluxo da interrupção se o sistema estiver travado. */
    if (sistema_travado) {
        PORTB &= ~(1 << PB1);
        return;
    }

    /** @brief 1. Tratamento do Giro de 180° tradicional (envolve penalidade/perda de vida). */
    if (giro_180_ativo) {
        PORTB &= ~(1 << PB1);
        contador_giro180++;

        /** @brief Tempo limite para desligar os motores após o giro mecânico ocorrer. */
        if (contador_giro180 >= 34) {  
            definir_motor_direito(0);
            definir_motor_esquerdo(0);
            
            /** @brief Tempo total de espera antes de liberar o controle novamente para o usuário. */
            if (contador_giro180 >= 346) {
                contador_giro180 = 0;
                giro_180_ativo   = 0;
                uint8_t lixeira = UDR0;
                (void)lixeira;
                UCSR0B |= (1 << RXEN0) | (1 << RXCIE0);
            }
        }
    } 
    /** @brief 2. Tratamento do Giro de 180° Isolado (acionado via botão do ESP32, sem gastar vidas). */
    else if (giro_180_isolado_ativo) {
        PORTB &= ~(1 << PB1);
        contador_giro180++;

        /** @brief Desliga os motores após o tempo necessário para completar o giro. */
        if (contador_giro180 >= 34) {  
            definir_motor_direito(0);
            definir_motor_esquerdo(0);
            
            /** @brief Retorna o controle quase imediatamente após o término da rotação. */
            if (contador_giro180 >= 40) {  
                contador_giro180       = 0;
                giro_180_isolado_ativo = 0;
                uint8_t lixeira = UDR0;
                (void)lixeira;
                UCSR0B |= (1 << RXEN0) | (1 << RXCIE0); 
            }
        }
    } 
    /** @brief 3. Operação Normal do robô monitorando o sensor LDR e piscando LEDs. */
    else {
        /** @brief Realiza a leitura atual do sensor LDR. */
        uint16_t leitura_atual_ldr = ler_sensor_ldr();
        /** @brief Compara se a leitura atual ultrapassa o limiar estipulado. */
        if (leitura_atual_ldr > limiar_ldr) {
            /** @brief Aciona a condição especial/penalidade caso o limiar seja excedido. */
            acionar_condicao_especial();
            return;
        }

        /** @brief Variável estática para armazenar o último índice de frame e prevenir travamentos na serial. */
        static uint8_t ultimo_indice = 0;
        if (indice_frame > 0 && indice_frame == ultimo_indice) {
            indice_frame = 0;
        }
        ultimo_indice = indice_frame;

        /** @brief Incrementa o contador para base de tempo de 1 segundo. */
        contador_1000ms++;
        /** @brief Verifica se o intervalo aproximado de 1000ms foi atingido. */
        if (contador_1000ms >= 62) {  
            contador_1000ms = 0;
            /** @brief Inverte o estado do pino PB1 (pisca LED de heartbeat/status). */
            PORTB ^= (1 << PB1);
        }
    }
}

/**
 * @brief Função principal do programa executada na inicialização do microcontrolador.
 * @return Retorna um valor inteiro (nunca retorna em sistemas embarcados devido ao loop infinito).
 */
int main(void) {
    /** @brief Configura os pinos de controle de direção dos motores como saídas no PORTD. */
    DDRD |= (1 << DDD7) | (1 << DDD5) | (1 << DDD1);
    /** @brief Configura os pinos de controle de direção e status como saídas no PORTB. */
    DDRB |= (1 << DDB4) | (1 << DDB3) | (1 << DDB2) | (1 << DDB1);

    /** @brief Configura os pinos dos LEDs de indicação de vidas (PC1, PC2, PC3) como saídas no PORTC. */
    DDRC  |= (1 << DDC3) | (1 << DDC2) | (1 << DDC1);
    /** @brief Inicializa os pinos de vida em nível alto (ligados). */
    PORTC |= (1 << PC3)  | (1 << PC2)  | (1 << PC1);

    /** @brief Configura o pino PC5 (botão de reset) como entrada com pull-up interno ativado. */
    DDRC  &= ~(1 << DDC5);
    PORTC |= (1 << PC5);

    /** @brief Inicializa o subsistema ADC para leitura do LDR. */
    inicializar_adc_ldr();
    long soma_leituras = 0;
    /** @brief Coleta 20 amostras iniciais para realizar a calibração da luz ambiente. */
    for (int i = 0; i < 20; i++) {
        soma_leituras += ler_sensor_ldr();
    }
    /** @brief Define o limiar do LDR somando uma margem de segurança ao valor médio obtido. */
    limiar_ldr = (uint16_t)(soma_leituras / 20) + 150;

    /** @brief Inicializa a comunicação serial UART. */
    inicializar_usart();
    /** @brief Inicializa o sistema de PWM nos motores. */
    inicializar_pwm();
    /** @brief Inicializa o Timer2 para temporizações. */
    inicializar_timer2();
    /** @brief Habilita globalmente as interrupções do microcontrolador. */
    sei();

    /** @brief Loop principal infinito do programa. */
    for (;;) {
        /** @brief Verifica se um novo frame foi recebido e se o robô não está em manobras ou travado. */
        if (frame_pronto && !giro_180_ativo && !giro_180_isolado_ativo && !sistema_travado) {
            /** @brief Desabilita temporariamente as interrupções para copiar dados atômicos da serial. */
            cli();
            valor_x      = buffer_frame[1];
            valor_y      = buffer_frame[2];
            valor_sw     = buffer_frame[3]; 
            frame_pronto = 0;
            /** @brief Reabilita as interrupções globais. */
            sei();

            /** @brief Verifica se o botão do joystick foi acionado (valor igual a 1). */
            if (valor_sw == 1) {
                /** @brief Dispara o giro de 180° isolado. */
                acionar_giro_180_isolado();
            } else {
                /** @brief Converte a leitura do eixo Y do joystick em aceleração/throttle. */
                int16_t aceleracao = aplicar_zona_morta(valor_y);
                /** @brief Converte a leitura do eixo X do joystick em comando de direção bruto. */
                int16_t direcao_cru = aplicar_zona_morta(valor_x);

                /** @brief Aplica uma redução na sensibilidade da curva para suavizar a pilotagem. */
                int16_t direcao = 0;
                if (direcao_cru > 30) {
                    direcao = direcao_cru - 30;
                } else if (direcao_cru < -30) {
                    direcao = direcao_cru + 30;
                } else {
                    direcao = 0;
                }

                /** @brief Calcula a velocidade mista resultante para o motor esquerdo (Diferencial). */
                int16_t vel_esq = aceleracao + direcao;
                /** @brief Calcula a velocidade mista resultante para o motor direito (Diferencial). */
                int16_t vel_dir = aceleracao - direcao;

                /** @brief Aplica a velocidade calculada no motor esquerdo. */
                definir_motor_esquerdo(vel_esq);
                /** @brief Aplica a velocidade calculada no motor direito. */
                definir_motor_direito(vel_dir);
            }
        }
    }
}
