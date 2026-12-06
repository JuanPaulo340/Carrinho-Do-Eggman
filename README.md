# Carrinho Do Eggman - Gigantes de MDF
[Documentação - Doxygen](https://juanpaulo340.github.io/Carrinho-Do-Eggman/files.html)

Projeto de carrinho gladiador baseado no "Egg Drillster" (Sonic the Hedgehog), desenvolvido para a avaliação P2 na disciplina de Programação de Hardware (6º semestre do curso de Engenharia de Computação - UNISANTA) ministrada pelo Prof. Sérgio Schina de Andrade. A proposta do trabalho é construir um robô controlado remotamente, equipado com um laser vermelho para atingir os adversários, um sensor LDR com difusor de 20mm para detectar acertos e 3 LEDs para contar as vidas.

<p align = "center">
  <img src = "assets/carrinho1.jpg" alt= "Foto do carrinho" width= "32%">
  <img src = "assets/carrinho2.jpg" alt= "Foto do carrinho" width= "32%">
  <img src = "assets/controle.jpg" alt= "Foto do controle" width= "32%">
</p>

## Estrutura mecânica
Tanto o carrinho quanto a caixa do controle e seus encaixes foram desenhados e cortados em MDF a laser. O carrinho usa duas rodas traseiras ligadas aos motores DC e uma roda boba de apoio na frente. Na face frontal do carrinho ficam os furos do laser e sensor LDR, junto com os 3 LEDs de vida logo acima. O arquivo .dxf com os cortes está em `Materiais/Cortes MDF - Encapsulamento.dxf` .
<p align = "center">
  <img src = "assets/encapsulamento.PNG" alt= "Peças do encapsulamento do projeto" width= "80%">
</p>

## Eletrônica
Os esquemáticos e o roteamento das placas foram feitos no KiCad. Os dois circuitos usam um regulador LM7805 para diminuir a tensão da bateria de 9V para 5V. O Carrinho utiliza um ATMEGA328P, com os motores DC sendo alimentados por um CI Ponte H L293D. Já o controle utiliza um ESP32 DEVKITV1. A comunicação entre o carrinho e o controle se dá por meio de radiofrequência (RF) usando UART. Os arquivos do projeto das PCBs estão em `Materiais/Circuitos - Carrinho_Controle.zip`.

### Esquemáticos e Roteamento das PCBs
#### Carrinho:
<p align = "center">
  <img src = "assets/pcb_carrinho.PNG" alt= "Roteamento da PCB do carrinho" width= "32%">
  <img src = "assets/circuito_carrinho.PNG" alt= "Esquemático do circuito do carrinho" width= "60%">
</p>

#### Controle:

<p align = "center">
  <img src = "assets/pcb_controle.PNG" alt= "Roteamento da PCB do controle" width= "46%">
  <img src = "assets/circuito_controle.PNG" alt= "Esquemático do circuito do controle" width= "46%">
</p>

## Organização do Repositório
- `Biblioteca/CarrinhoEggman/`: código do carrinho separado com biblioteca (`CarrinhoEggman.h` e `CarrinhoEggman.c`) e arquivos já compilados (`carrinho.elf` e `carrinho.hex`).
- `Codigo_do_Carrinho/`: mesmo código do carrinho mas em um arquivo único (.c).
- `Codigo_do_Controle/`: código do controle remoto para o ESP32.
- `Documentação/`: documentação feita com o Doxygen.
- `Materiais/`: projeto do Kicad dos circuitos e desenho dos encapsulamentos de MDF.
- `assets/`: fotos do projeto.

## Integrantes:
- Juan Paulo Pereira Ornelo - RA: 240288
- Lucas de Farias de Carvalho - RA: 228390
- Pedro Henrique Araujo de Sousa - RA: 240310
