# Configurações do Microcontrolador e Frequência
MCU = atmega328p
F_CPU = 16000000UL
BAUD = 2400

# Porta serial do seu computador (ajuste para a sua porta, ex: COM3, COM4, etc.)
PORT = COM3

# Ferramentas de Compilação para AVR
CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

# Flags de Compilação
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -O3 -Wall -Wextra -std=gnu99

# Nome do arquivo final gerado (hexadecimal)
TARGET = carrinho

# Arquivos fontes do seu projeto (o Makefile junta os dois automaticamente)
SOURCES = main.c CarrinhoEggman.c
OBJECTS = $(SOURCES:.c=.o)

# Regra padrão: compila e gera o arquivo .hex
all: $(TARGET).hex

# Gera o arquivo executável ELF
$(TARGET).elf: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

# Converte o ELF para o formato Intel HEX (entendido pelo gravador)
%.hex: %.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Regra genérica para compilar os arquivos .c em .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Comando para gravar via USB mantendo o bootloader (Arduino Uno/Nano)
upload: $(TARGET).hex
	$(AVRDUDE) -c arduino -p $(MCU) -P $(PORT) -b 115200 -D -U flash:w:$(TARGET).hex:i

# Limpa os arquivos temporários gerados na compilação
clean:
	rm -f *.o *.elf *.hex

.PHONY: all upload clean