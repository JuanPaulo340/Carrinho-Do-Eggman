/**
 * @file Codigo_do_Controle.ino
 * @brief Transmissor RF com ESP32 para controle de joystick e botão de 180°.
 * @author Juan Paulo (RA: 240288), Lucas de Farias (RA: 228390) e Pedro Henrique (RA: 240310)
 * @date 2026
 */

// Define uma instância da Serial por Hardware (UART2) no ESP32 para gerenciar a comunicação com o módulo RF.
HardwareSerial rf(2);  

// Declara a constante do pino GPIO 33 conectado ao potenciômetro do eixo X do joystick.
const int pinoX      = 33;  
// Declara a constante do pino GPIO 32 conectado ao potenciômetro do eixo Y do joystick.
const int pinoY      = 32;  
// Declara a constante do pino GPIO 18 conectado ao botão tátil para o comando de giro de 180°.
const int pinoBtn180 = 18;  
// Declara a constante do pino GPIO 17 (TX2) que envia os dados seriais para o módulo transmissor RF.
const int pinoTx     = 17;  

/**
 * @brief Configurações iniciais do microcontrolador ESP32.
 * 
 * Inicializa a Serial de depuração, a Serial do RF com taxa de 2400 bauds 
 * e define o pino do botão como entrada com resistor de pull-up interno.
 */
void setup() {
    // Inicializa a comunicação serial USB com o computador a 115200 bps para monitoramento.
    Serial.begin(115200);
    // Inicializa a UART2 (rf) a 2400 bauds, configurando 8 bits de dados, sem paridade, 1 bit de parada, desativando o pino RX (-1) e definindo o TX no pinoTx.
    rf.begin(2400, SERIAL_8N1, -1, pinoTx);
    // Configura o pino do botão como entrada digital ativando o resistor de pull-up interno (evita flutuação quando solto).
    pinMode(pinoBtn180, INPUT_PULLUP);
}

/**
 * @brief Loop principal de execução.
 * 
 * Realiza a leitura analógica dos eixos do joystick (convertendo de 12 bits 
 * para 8 bits), aplica a lógica de zonas mortas e inversão de eixo, lê o estado 
 * do botão, monta o pacote de dados e o transmite via RF.
 */
void loop() {
    // Lê o valor analógico do eixo X (0 a 4095 no ESP32) e desloca 4 bits à direita (divide por 16), convertendo para a faixa de 0 a 255.
    int leituraX = analogRead(pinoX) >> 4;
    // Lê o valor analógico do eixo Y (0 a 4095) e desloca 4 bits à direita, convertendo para a faixa de 0 a 255.
    int leituraY = analogRead(pinoY) >> 4;
    
    // Subtrai o valor de 255 para inverter a direção do eixo X (espelha o movimento caso a orientação física exija).
    leituraX = 255 - leituraX;

    // Inicializa a variável 'x' com 128 (ponto central neutro do joystick).
    uint8_t x = 128;
    // Verifica se a leitura do eixo X está abaixo do centro menos a zona morta (108).
    if (leituraX < (118 - 10)) {
        // Mapeia a faixa inferior (0 a 108) proporcionalmente para a saída de 0 a 127.
        x = map(leituraX, 0, 108, 0, 127);
    } 
    // Verifica se a leitura do eixo X está acima do centro mais a zona morta (128).
    else if (leituraX > (118 + 10)) {
        // Mapeia a faixa superior (128 a 255) proporcionalmente para a saída de 129 a 255.
        x = map(leituraX, 128, 255, 129, 255);
    }

    // Inicializa a variável 'y' com 128 (ponto central neutro do joystick).
    uint8_t y = 128;
    // Verifica se a leitura do eixo Y está abaixo do centro menos a zona morta (108).
    if (leituraY < (118 - 10)) {
        // Mapeia a faixa inferior (0 a 108) proporcionalmente para a saída de 0 a 127.
        y = map(leituraY, 0, 108, 0, 127);
    } 
    // Verifica se a leitura do eixo Y está acima do centro mais a zona morta (128).
    else if (leituraY > (118 + 10)) {
        // Mapeia a faixa superior (128 a 255) proporcionalmente para a saída de 129 a 255.
        y = map(leituraY, 128, 255, 129, 255);
    }

    // Garante que o valor da variável 'x' nunca ultrapasse o limite máximo de 8 bits (255).
    if (x > 255) x = 255;
    // Garante que o valor da variável 'y' nunca ultrapasse o limite máximo de 8 bits (255).
    if (y > 255) y = 255;

    // Lê o estado digital do botão: como usa PULL_UP, pressionar conecta ao GND (LOW), resultando em 1; solto resulta em 0.
    uint8_t botao = (digitalRead(pinoBtn180) == LOW) ? 1 : 0;

    // Cria um array de 4 bytes contendo o byte de sincronismo (0xAA), os valores mapeados de X e Y, e o estado do botão.
    uint8_t pacote[4] = { 0xAA, x, y, botao };
    // Envia o vetor de 4 bytes através do módulo transmissor RF conectado na UART2.
    rf.write(pacote, 4);

    // Imprime no Monitor Serial os valores atuais formatados para depuração em tempo real.
    Serial.printf("X: %3d | Y: %3d | Botao 18: %s\n", x, y, botao ? "ON" : "OFF");
    
    // Aguarda um intervalo de 10 milissegundos antes de iniciar o próximo ciclo de leitura.
    delay(10);
}
