# painel-c4-arduino
Simulador tático de C4 (estilo CS:GO) com interface web via Web Serial API, Arduino com teclado matricial, LEDs, buzzer e efeitos sonoros personalizados.
# 💣 C4 Tático — Arduino + Painel Web (Web Serial)

Projeto de simulador tático de C4 inspirado em CS:GO, integrando um **Arduino com teclado matricial, LEDs e buzzer** a um **painel web interativo** conectado diretamente pelo navegador via **Web Serial API** (`9600` baud).

Também conta com um **simulador integrado no próprio site**, permitindo testar todas as funções mesmo sem o Arduino conectado.

## ✨ Funcionalidades

- **Armamento e Defuse:** Senha `1234567` para armar e desarmar a bomba, com suporte a rearmamento logo após o defuse.
- **Comunicação em Tempo Real:** Integração direta entre o Arduino e o navegador usando Web Serial API (Chrome/Edge).
- **Áudios Personalizados Isolados:** Suporte para carregar seus próprios arquivos `.mp3` de *Bomb has been planted*, *Bomb has been defused* e *Explosão*, sem sobreposição de sons artificiais.
- **Feedback Visual e Sonoro:** Contagem regressiva sincronizada, animação de detonação no visor e controle de LEDs/buzzer no hardware.
- **Botão de Reset Físico:** Reinicia o estado e aborta a contagem imediatamente.

## 🔌 Pinagem do Arduino

| Componente | Pino no Arduino | Observação |
| :--- | :---: | :--- |
| **Botão de Reset** | `A0` | Ativo em `HIGH` (usar resistor pull-down de 10 kΩ para o `GND`) |
| **LED Amarelo** | `9` | Indicação de status/armamento |
| **Buzzer** | `10` | Bipes de tecla e contagem |
| **LED Vermelho** | `11` | Indicação de alerta/detonação |
| **Teclado Matricial** | Pinos digitais | Configurado via biblioteca `Keypad` |

## 📂 Arquivos do Projeto

- `c4_painel.html` — Interface web tática da C4, controle via Web Serial e simulador integrado.
- `c4_arduino_serial.ino` — Código-fonte para carregar no Arduino IDE.
- Arquivos `.mp3` (opcionais) — Áudios de *planted*, *defused* e *explode* selecionáveis direto pelo painel.

## 🚀 Como Usar

1. **Arduino:** Abra o arquivo `c4_arduino_serial.ino` no Arduino IDE, instale a biblioteca `Keypad` (se ainda não tiver) e faça o upload para a placa.
2. **Painel Web:** Abra `c4_painel.html` no Google Chrome ou Microsoft Edge (ou acesse pelo link do GitHub Pages).
3. **Conectar:** Clique no botão de conectar serial no painel e selecione a porta COM do Arduino (`9600` baud).
4. **Áudios:** Carregue os arquivos `.mp3` pelos botões do painel ou deixe-os na mesma pasta do HTML.
5. **Operação:** Digite `1234567` para armar a C4 e `1234567` novamente durante a contagem para desarmar.

Como suporte usei essa montagem https://www.tinkercad.com/things/bj9ZTnkJzWy-csgo-cs2-bomb
