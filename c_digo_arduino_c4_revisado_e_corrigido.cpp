#include <Keypad.h>

// Definição segura dos pinos de hardware (evita conflitos de macro com #define)
const byte PIN_BUZZER = 10;
const byte PIN_RESET = A0;
const byte PIN_LED_R = 11;
const byte PIN_LED_Y = 9;

// Configuração do teclado matricial 4x3
const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Códigos de retorno das rotinas de espera (uso de byte evita erro de protótipo no Arduino IDE)
const byte WAIT_TIMEOUT = 0;
const byte WAIT_DEFUSED = 1;
const byte WAIT_RESET = 2;

// Senha de armamento (7 dígitos) e código de defuse (7 dígitos)
const byte CODE_LEN = 7;
char password[CODE_LEN + 1];
const char masterKey[CODE_LEN + 1] = "1234567";

char defuseInput[CODE_LEN + 1];
const char defuseKey[CODE_LEN + 1] = "1234567";

byte indicator = 0;
byte defuseIndicator = 0;

// Controle de debounce e detecção de borda do botão de reset (A0)
bool ultimoEstadoReset = LOW;
unsigned long ultimoTempoResetMs = 0;
const unsigned long RESET_DEBOUNCE_MS = 60;

// Tabela de intervalos da contagem regressiva (em milissegundos)
const int tempos[] = {
  1000, 975, 950, 925, 900, 875, 850, 825, 800, 775,
  750, 725, 700, 675, 650, 625, 600, 575, 550, 500,
  475, 450, 425, 400, 375, 350, 325, 300, 275, 250,
  225, 200, 175, 150, 125, 100, 75, 50, 25
};
const int totalPassos = sizeof(tempos) / sizeof(tempos[0]);
const int finais[] = {75, 50, 25};

// Consome eventos pendentes do teclado para manter a máquina de estados da biblioteca sincronizada
void drenarTeclado() {
  while (keypad.getKey() != NO_KEY) {
    // descarta teclas residuais
  }
}

// Detecta pressionamento único (borda de subida) no botão de reset com debounce
bool resetPressionado() {
  bool leitura = digitalRead(PIN_RESET);
  unsigned long agora = millis();
  bool acionado = false;

  if (leitura == HIGH && ultimoEstadoReset == LOW && (agora - ultimoTempoResetMs) >= RESET_DEBOUNCE_MS) {
    acionado = true;
    ultimoTempoResetMs = agora;
  }

  ultimoEstadoReset = leitura;
  return acionado;
}

// Limpa buffers, restaura LEDs e notifica o painel serial
void resetInput(bool anunciar = true) {
  noTone(PIN_BUZZER);
  digitalWrite(PIN_LED_R, LOW);
  digitalWrite(PIN_LED_Y, HIGH);

  indicator = 0;
  defuseIndicator = 0;
  password[0] = '\0';
  defuseInput[0] = '\0';

  drenarTeclado();

  if (anunciar) {
    Serial.println("CLR");
  }
}

// Espera não-bloqueante para pausas (erro/detonação) mantendo o teclado ativo e aceitando reset
bool aguardarComReset(unsigned long duracaoMs) {
  unsigned long inicio = millis();
  while ((unsigned long)(millis() - inicio) < duracaoMs) {
    // Mantém a varredura interna da biblioteca Keypad atualizada durante a pausa
    keypad.getKey();

    if (resetPressionado()) {
      resetInput(true);
      return true;
    }
  }
  return false;
}

// Aguarda um intervalo durante a contagem verificando teclas de defuse e botão de reset
byte aguardarComDefuse(unsigned long duracaoMs) {
  unsigned long inicio = millis();

  while ((unsigned long)(millis() - inicio) < duracaoMs) {
    if (resetPressionado()) {
      resetInput(true);
      return WAIT_RESET;
    }

    char key = keypad.getKey();
    if (key != NO_KEY) {
      Serial.print("KEY:");
      Serial.println(key);

      if (defuseIndicator < CODE_LEN) {
        defuseInput[defuseIndicator] = key;
        defuseIndicator++;
        defuseInput[defuseIndicator] = '\0';

        if (defuseIndicator == CODE_LEN) {
          if (!strcmp(defuseInput, defuseKey)) {
            noTone(PIN_BUZZER);
            digitalWrite(PIN_LED_R, LOW);
            digitalWrite(PIN_LED_Y, LOW);
            Serial.println("DEFUSED");

            // Sinal sonoro curto de confirmação de defuse
            tone(PIN_BUZZER, 1100, 120);
            aguardarComReset(140);
            tone(PIN_BUZZER, 1450, 180);
            aguardarComReset(200);
            noTone(PIN_BUZZER);

            return WAIT_DEFUSED;
          } else {
            Serial.println("ERR");
            tone(PIN_BUZZER, 300, 200);
            defuseIndicator = 0;
            defuseInput[0] = '\0';
          }
        }
      }
    }
  }

  return WAIT_TIMEOUT;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_Y, OUTPUT);
  pinMode(PIN_RESET, INPUT);

  // Debounce adequado para teclados matriciais de membrana 4x3
  keypad.setDebounceTime(30);
  keypad.setHoldTime(500);

  ultimoEstadoReset = digitalRead(PIN_RESET);
  resetInput(true);
}

void loop() {
  if (resetPressionado()) {
    resetInput(true);
  }

  digitalWrite(PIN_LED_Y, HIGH);

  char key = keypad.getKey();
  if (key != NO_KEY) {
    if (indicator < CODE_LEN) {
      password[indicator] = key;
      indicator++;
      password[indicator] = '\0';

      Serial.print("KEY:");
      Serial.println(key);
    }
  }

  if (indicator == CODE_LEN) {
    if (!strcmp(password, masterKey)) {
      digitalWrite(PIN_LED_Y, LOW);
      defuseIndicator = 0;
      defuseInput[0] = '\0';
      Serial.println("ARMED");

      byte resultado = WAIT_TIMEOUT;

      // Ciclos principais da contagem regressiva
      for (int i = 0; i < totalPassos; i++) {
        tone(PIN_BUZZER, 800, 100);
        digitalWrite(PIN_LED_R, HIGH);

        resultado = aguardarComDefuse(100);
        if (resultado != WAIT_TIMEOUT) {
          break;
        }

        digitalWrite(PIN_LED_R, LOW);

        resultado = aguardarComDefuse((unsigned long)tempos[i]);
        if (resultado != WAIT_TIMEOUT) {
          break;
        }
      }

      // Intervalos finais rápidos caso ainda não tenha sido defusada nem resetada
      if (resultado == WAIT_TIMEOUT) {
        for (int i = 0; i < 3; i++) {
          tone(PIN_BUZZER, 800, 100);
          digitalWrite(PIN_LED_R, HIGH);

          resultado = aguardarComDefuse((unsigned long)finais[i]);
          if (resultado != WAIT_TIMEOUT) {
            break;
          }

          digitalWrite(PIN_LED_R, LOW);

          resultado = aguardarComDefuse(10);
          if (resultado != WAIT_TIMEOUT) {
            break;
          }
        }
      }

      if (resultado == WAIT_RESET) {
        // Já foi resetado dentro de aguardarComDefuse()
        return;
      } else if (resultado == WAIT_DEFUSED) {
        // Deixa em estado defusado e pronto para reset (A0) ou novo arme (1234567)
        noTone(PIN_BUZZER);
        digitalWrite(PIN_LED_R, LOW);
        digitalWrite(PIN_LED_Y, HIGH);
        indicator = 0;
        defuseIndicator = 0;
        password[0] = '\0';
        defuseInput[0] = '\0';
        drenarTeclado();
      } else {
        // Detonação: LED vermelho aceso e comando DETONATED (sem bip contínuo)
        noTone(PIN_BUZZER);
        digitalWrite(PIN_LED_R, HIGH);
        Serial.println("DETONATED");
        aguardarComReset(10000);
        digitalWrite(PIN_LED_R, LOW);
        resetInput(true);
      }
    } else {
      Serial.println("ERR");
      aguardarComReset(3000);
      resetInput(true);
    }
  }
}