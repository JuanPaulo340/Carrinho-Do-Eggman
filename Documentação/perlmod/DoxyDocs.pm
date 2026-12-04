$doxydocs=
{
  classes => [
  ],
  concepts => [
  ],
  modules => [
  ],
  namespaces => [
  ],
  files => [
    {
      name => 'CarrinhoEggman.c',
      includes => [
        {
          name => 'CarrinhoEggman.h',
          ref => '_carrinho_eggman_8h'
        }
      ],
      included_by => [
      ],
      functions => {
        members => [
          {
            kind => 'function',
            name => 'inicializar_usart',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa o módulo USART para comunicação serial assíncrona. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_pwm',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa os pinos e os Timers (Timer0 e Timer1) para controle PWM dos motores. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_timer2',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa o Timer2 para gerar interrupções periódicas de base de tempo. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_adc_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Configura os pinos e registradores do conversor Analógico-Digital (ADC) para o sensor LDR. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'ler_sensor_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Realiza a leitura analógica do sensor LDR conectado ao ADC. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  return => [
                    {
                      type => 'text',
                      content => 'Retorna o valor digital convertido de 10 bits (0 a 1023). '
                    }
                  ]
                }
              ]
            },
            type => 'uint16_t',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'aplicar_zona_morta',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Aplica uma zona morta e remapeia a leitura do joystick para a faixa de PWM. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'leitura'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor bruto de 8 bits lido do eixo do joystick (0 a 255). '
                        }
                      ]
                    }
                  ]
                },
                {
                  return => [
                    {
                      type => 'text',
                      content => 'Retorna o valor processado e dimensionado (-255 a 255). '
                    }
                  ]
                }
              ]
            },
            type => 'int16_t',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'leitura',
                type => 'uint8_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'definir_motor_esquerdo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Define a velocidade, sentido de rotação e acionamento do motor esquerdo. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'velocidade'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor numérico da velocidade desejada (-255 a 255). '
                        }
                      ]
                    }
                  ]
                }
              ]
            },
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'velocidade',
                type => 'int16_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'definir_motor_direito',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Define a velocidade, sentido de rotação e acionamento do motor direito. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'velocidade'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor numérico da velocidade desejada (-255 a 255). '
                        }
                      ]
                    }
                  ]
                }
              ]
            },
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'velocidade',
                type => 'int16_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'reiniciar_sistema',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Reseta todas as variáveis de estado, contadores, vidas e destrava o sistema. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'acionar_condicao_especial',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Executa a rotina correspondente ao acionamento de uma condição especial (detecção pelo LDR). '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'acionar_giro_180_isolado',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Aciona o giro de 180° de forma isolada (solicitado via botão, sem gastar vidas). '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'setup',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Configura pinos, ADC, PWM, USART, Timer2 e realiza a calibração inicial do LDR. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'spindash',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Executa o loop principal de processamento de dados do joystick e controle do carrinho. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'ISR',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Vetor de interrupção para recepção de dados via UART (RX). '
                }
              ]
            },
            detailed => {},
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'USART_RX_vect'
              }
            ]
          },
          {
            kind => 'function',
            name => 'ISR',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Vetor de interrupção de comparação do Timer2 para temporizações e leitura do LDR. '
                }
              ]
            },
            detailed => {},
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'TIMER2_COMPA_vect'
              }
            ]
          }
        ]
      },
      variables => {
        members => [
          {
            kind => 'variable',
            name => 'buffer_frame',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Buffer que armazena os bytes do frame recebido via UART. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t',
            arguments => '[4]',
            initializer => '= {0}'
          },
          {
            kind => 'variable',
            name => 'indice_frame',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Índice atual de controle para preenchimento do frame UART. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'frame_pronto',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que um frame completo e válido foi recebido. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'giro_180_ativo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão (com perda de vida).'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão. '
                }
              ]
            },
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'giro_180_isolado_ativo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado (via botão, sem gastar vidas).'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado. '
                }
              ]
            },
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'contador_giro180',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ticks para temporizar a duração do giro de 180°. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint16_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'contador_ocorrencias',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas (controla os LEDs em PC1, PC2 e PC3).'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas. '
                }
              ]
            },
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'sistema_travado',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado após esgotar as ocorrências.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado. '
                }
              ]
            },
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'limiar_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do LDR calibrado no início da execução. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do sensor LDR calibrado no início da execução.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do LDR calibrado no início da execução. '
                }
              ]
            },
            type => 'uint16_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'contador_1000ms',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms no Timer2. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms (1 segundo) no Timer2.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms no Timer2. '
                }
              ]
            },
            type => 'volatile uint8_t',
            initializer => '= 0'
          },
          {
            kind => 'variable',
            name => 'valor_x',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick (padrão centralizado em 128).'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick. '
                }
              ]
            },
            type => 'uint8_t',
            initializer => '= 128'
          },
          {
            kind => 'variable',
            name => 'valor_y',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick (padrão centralizado em 128).'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick. '
                }
              ]
            },
            type => 'uint8_t',
            initializer => '= 128'
          },
          {
            kind => 'variable',
            name => 'valor_sw',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão do joystick. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão (Switch) do joystick.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão do joystick. '
                }
              ]
            },
            type => 'uint8_t',
            initializer => '= 0'
          }
        ]
      },
      brief => {
        doc => [
          {
            type => 'parbreak'
          },
          {
            type => 'text',
            content => 'Implementação das funções, interrupções e rotinas da biblioteca CarrinhoEggman. '
          }
        ]
      },
      detailed => {
        doc => [
          {
            type => 'parbreak'
          },
          {
            author => [
              {
                type => 'text',
                content => 'Juan Paulo '
              }
            ]
          },
          {
            date => [
              {
                type => 'text',
                content => '2026 '
              }
            ]
          }
        ]
      }
    },
    {
      name => 'CarrinhoEggman.h',
      includes => [
        {
          name => 'avr/io.h'
        },
        {
          name => 'avr/interrupt.h'
        }
      ],
      included_by => [
        {
          name => 'CarrinhoEggman.c',
          ref => '_carrinho_eggman_8c'
        },
        {
          name => 'main.c',
          ref => 'main_8c'
        }
      ],
      defines => {
        members => [
          {
            kind => 'define',
            name => 'F_CPU',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Frequência do clock do microcontrolador (16 MHz). '
                }
              ]
            },
            detailed => {},
            initializer => '16000000UL'
          },
          {
            kind => 'define',
            name => 'BAUD',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Velocidade de comunicação serial (Baud Rate). '
                }
              ]
            },
            detailed => {},
            initializer => '2400'
          },
          {
            kind => 'define',
            name => 'UBRR_VAL',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor calculado para o registrador UBRR da USART. '
                }
              ]
            },
            detailed => {},
            initializer => '((F_CPU / 16 / BAUD) - 1)'
          },
          {
            kind => 'define',
            name => 'CABECALHO_FRAME',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Byte de cabeçalho para validação do pacote de dados recebido via UART. '
                }
              ]
            },
            detailed => {},
            initializer => '0xAA'
          },
          {
            kind => 'define',
            name => 'TAMANHO_FRAME',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Tamanho total de bytes de cada frame de dados recebido. '
                }
              ]
            },
            detailed => {},
            initializer => '4'
          },
          {
            kind => 'define',
            name => 'ZONA_MORTA_JOYSTICK',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Zona morta do joystick para evitar comandos acidentais com o stick centralizado. '
                }
              ]
            },
            detailed => {},
            initializer => '20'
          },
          {
            kind => 'define',
            name => 'PWM_MINIMO_INERCIA',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor mínimo de PWM necessário para vencer a inércia mecânica dos motores. '
                }
              ]
            },
            detailed => {},
            initializer => '35'
          }
        ]
      },
      functions => {
        members => [
          {
            kind => 'function',
            name => 'inicializar_usart',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa o módulo USART para comunicação serial assíncrona. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_pwm',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa os pinos e os Timers (Timer0 e Timer1) para controle PWM dos motores. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_timer2',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Inicializa o Timer2 para gerar interrupções periódicas de base de tempo. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'inicializar_adc_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Configura os pinos e registradores do conversor Analógico-Digital (ADC) para o sensor LDR. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'ler_sensor_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Realiza a leitura analógica do sensor LDR conectado ao ADC. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  return => [
                    {
                      type => 'text',
                      content => 'Retorna o valor digital convertido de 10 bits (0 a 1023). '
                    }
                  ]
                }
              ]
            },
            type => 'uint16_t',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'aplicar_zona_morta',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Aplica uma zona morta e remapeia a leitura do joystick para a faixa de PWM. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'leitura'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor bruto de 8 bits lido do eixo do joystick (0 a 255). '
                        }
                      ]
                    }
                  ]
                },
                {
                  return => [
                    {
                      type => 'text',
                      content => 'Retorna o valor processado e dimensionado (-255 a 255). '
                    }
                  ]
                }
              ]
            },
            type => 'int16_t',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'leitura',
                type => 'uint8_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'definir_motor_esquerdo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Define a velocidade, sentido de rotação e acionamento do motor esquerdo. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'velocidade'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor numérico da velocidade desejada (-255 a 255). '
                        }
                      ]
                    }
                  ]
                }
              ]
            },
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'velocidade',
                type => 'int16_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'definir_motor_direito',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Define a velocidade, sentido de rotação e acionamento do motor direito. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  params => [
                    {
                      parameters => [
                        {
                          name => 'velocidade'
                        }
                      ],
                      doc => [
                        {
                          type => 'text',
                          content => 'Valor numérico da velocidade desejada (-255 a 255). '
                        }
                      ]
                    }
                  ]
                }
              ]
            },
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                declaration_name => 'velocidade',
                type => 'int16_t'
              }
            ]
          },
          {
            kind => 'function',
            name => 'reiniciar_sistema',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Reseta todas as variáveis de estado, contadores, vidas e destrava o sistema. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'acionar_condicao_especial',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Executa a rotina correspondente ao acionamento de uma condição especial (detecção pelo LDR). '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'acionar_giro_180_isolado',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Aciona o giro de 180° de forma isolada (solicitado via botão, sem gastar vidas). '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'setup',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Configura pinos, ADC, PWM, USART, Timer2 e realiza a calibração inicial do LDR. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          },
          {
            kind => 'function',
            name => 'spindash',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Executa o loop principal de processamento de dados do joystick e controle do carrinho. '
                }
              ]
            },
            detailed => {},
            type => 'void',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          }
        ]
      },
      variables => {
        members => [
          {
            kind => 'variable',
            name => 'buffer_frame',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Buffer que armazena os bytes do frame recebido via UART. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t',
            arguments => '[4]'
          },
          {
            kind => 'variable',
            name => 'indice_frame',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Índice atual de controle para preenchimento do frame UART. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'frame_pronto',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que um frame completo e válido foi recebido. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'giro_180_ativo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão (com perda de vida). '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar a manobra de giro de 180° padrão (com perda de vida). '
                }
              ]
            },
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'giro_180_isolado_ativo',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado (via botão, sem gastar vidas). '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag de controle para ativar o giro de 180° isolado (via botão, sem gastar vidas). '
                }
              ]
            },
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'contador_giro180',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ticks para temporizar a duração do giro de 180°. '
                }
              ]
            },
            detailed => {},
            type => 'volatile uint16_t'
          },
          {
            kind => 'variable',
            name => 'contador_ocorrencias',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas (controla os LEDs em PC1, PC2 e PC3). '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador de ocorrências/vidas perdidas (controla os LEDs em PC1, PC2 e PC3). '
                }
              ]
            },
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'sistema_travado',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado após esgotar as ocorrências. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Flag indicando que o sistema foi totalmente travado após esgotar as ocorrências. '
                }
              ]
            },
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'limiar_ldr',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do sensor LDR calibrado no início da execução. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do LDR calibrado no início da execução.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Limiar de luminosidade do sensor LDR calibrado no início da execução. '
                }
              ]
            },
            type => 'uint16_t'
          },
          {
            kind => 'variable',
            name => 'contador_1000ms',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms (1 segundo) no Timer2. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms no Timer2.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Contador auxiliar para gerar a base de tempo de 1000ms (1 segundo) no Timer2. '
                }
              ]
            },
            type => 'volatile uint8_t'
          },
          {
            kind => 'variable',
            name => 'valor_x',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick (padrão centralizado em 128). '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo X lido do joystick (padrão centralizado em 128). '
                }
              ]
            },
            type => 'uint8_t'
          },
          {
            kind => 'variable',
            name => 'valor_y',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick (padrão centralizado em 128). '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do eixo Y lido do joystick (padrão centralizado em 128). '
                }
              ]
            },
            type => 'uint8_t'
          },
          {
            kind => 'variable',
            name => 'valor_sw',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão (Switch) do joystick. '
                }
              ]
            },
            detailed => {
              doc => [
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão do joystick.'
                },
                {
                  type => 'parbreak'
                },
                {
                  type => 'text',
                  content => 'Valor do botão (Switch) do joystick. '
                }
              ]
            },
            type => 'uint8_t'
          }
        ]
      },
      brief => {
        doc => [
          {
            type => 'parbreak'
          },
          {
            type => 'text',
            content => 'Arquivo de cabeçalho da biblioteca CarrinhoEggman para controle AVR (ATmega328P). '
          }
        ]
      },
      detailed => {
        doc => [
          {
            type => 'parbreak'
          },
          {
            type => 'text',
            content => 'Contém as definições de macros, protótipos de funções e declarações de variáveis globais compartilhadas para controle de motores, joystick, comunicação serial e sensor LDR. '
          },
          {
            author => [
              {
                type => 'text',
                content => 'Juan Paulo '
              }
            ]
          },
          {
            date => [
              {
                type => 'text',
                content => '2026 '
              }
            ]
          }
        ]
      }
    },
    {
      name => 'main.c',
      includes => [
        {
          name => 'CarrinhoEggman.h',
          ref => '_carrinho_eggman_8h'
        }
      ],
      included_by => [
      ],
      functions => {
        members => [
          {
            kind => 'function',
            name => 'main',
            virtualness => 'non-virtual',
            protection => 'public',
            static => 'no',
            brief => {},
            detailed => {},
            type => 'int',
            const => 'no',
            volatile => 'no',
            parameters => [
              {
                type => 'void'
              }
            ]
          }
        ]
      },
      brief => {
        doc => [
          {
            type => 'parbreak'
          },
          {
            type => 'text',
            content => 'Arquivo principal do carrinho controlado por joystick e sensor LDR. '
          }
        ]
      },
      detailed => {}
    }
  ],
  groups => [
  ],
  pages => [
  ]
};
1;
