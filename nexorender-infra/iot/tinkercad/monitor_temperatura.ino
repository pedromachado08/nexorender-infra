#include <LiquidCrystal.h>

const int PIN_SENSOR   = A0;
const int PIN_BUZZER   = 6;
const int PIN_BOTAO    = 7;
const int PIN_VERDE    = 8;
const int PIN_AMARELO  = 9;
const int PIN_VERMELHO = 10;

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const float T_ATENCAO = 28.0;
const float T_CRITICO = 32.0;

const float V_MIN_SENSOR = 0.05;
const float V_MAX_SENSOR = 1.80;

const unsigned long INTERVALO_MS = 1000UL;
const unsigned long SILENCIO_MS = 300000UL;

const int N_MEDIA = 10;

enum {
  NORMAL = 0,
  ATENCAO = 1,
  CRITICO = 2,
  FALHA = 3
};

float amostras[N_MEDIA];

int idxAmostra = 0;
int nAmostras = 0;
int estado = NORMAL;

float tMin = 1000.0;
float tMax = -1000.0;

bool silenciado = false;
bool piscar = false;
bool botaoAnterior = HIGH;

unsigned long inicioSilencio = 0;
unsigned long ultimaLeitura = 0;

float leituraParaTensao(int leitura) {
  return leitura * (5.0 / 1024.0);
}

float tensaoParaCelsius(float volts) {
  return (volts - 0.5) * 100.0;
}

bool sensorValido(float volts) {
  return volts >= V_MIN_SENSOR &&
         volts <= V_MAX_SENSOR;
}

int classificar(float temperatura) {

  if (temperatura >= T_CRITICO) {
    return CRITICO;
  }

  if (temperatura >= T_ATENCAO) {
    return ATENCAO;
  }

  return NORMAL;
}

float mediaMovel(float valor) {

  amostras[idxAmostra] = valor;

  idxAmostra = (idxAmostra + 1) % N_MEDIA;

  if (nAmostras < N_MEDIA) {
    nAmostras++;
  }

  float soma = 0;

  for (int i = 0; i < nAmostras; i++) {
    soma += amostras[i];
  }

  return soma / nAmostras;
}

const char* nomeEstado(int e) {

  switch (e) {

    case NORMAL:
      return "NORMAL";

    case ATENCAO:
      return "ATENCAO";

    case CRITICO:
      return "CRITICO";

    default:
      return "FALHA";
  }
}

void atualizarSaidas(float tAtual, float tMedia) {

  digitalWrite(
    PIN_VERDE,
    estado == NORMAL ? HIGH : LOW
  );

  digitalWrite(
    PIN_AMARELO,
    estado == ATENCAO ? HIGH : LOW
  );

  if (estado == FALHA) {

    piscar = !piscar;

    digitalWrite(
      PIN_VERMELHO,
      piscar ? HIGH : LOW
    );

  } else {

    digitalWrite(
      PIN_VERMELHO,
      estado == CRITICO ? HIGH : LOW
    );
  }

  if ((estado == CRITICO || estado == FALHA)
      && !silenciado) {

    tone(PIN_BUZZER, 2000, 300);

  } else {

    noTone(PIN_BUZZER);
  }

  lcd.clear();
  lcd.setCursor(0, 0);

  if (estado == FALHA) {

    lcd.print("FALHA NO SENSOR");

  } else {

    lcd.print("T:");
    lcd.print(tAtual, 1);

    lcd.print(" M:");
    lcd.print(tMedia, 1);
  }

  lcd.setCursor(0, 1);
  lcd.print(nomeEstado(estado));

  if (silenciado &&
      (estado == CRITICO || estado == FALHA)) {

    lcd.print(" (mudo)");
  }
}

void enviarSerial(float tAtual, float tMedia) {

  Serial.print("Temperatura: ");
  Serial.print(tAtual, 1);
  Serial.print(" C");

  Serial.print(" | Media: ");
  Serial.print(tMedia, 1);
  Serial.print(" C");

  Serial.print(" | Estado: ");
  Serial.print(nomeEstado(estado));

  Serial.print(" | Min: ");
  Serial.print(tMin, 1);

  Serial.print(" | Max: ");
  Serial.print(tMax, 1);

  Serial.print(" | Alarme: ");

  if (silenciado) {

    Serial.println("SILENCIADO");

  } else if (estado == CRITICO ||
             estado == FALHA) {

    Serial.println("ATIVO");

  } else {

    Serial.println("DESLIGADO");
  }
}

void autoteste() {

  lcd.print("NexoRender CPD");

  lcd.setCursor(0, 1);
  lcd.print("Autoteste...");

  int leds[3] = {
    PIN_VERDE,
    PIN_AMARELO,
    PIN_VERMELHO
  };

  for (int i = 0; i < 3; i++) {

    digitalWrite(leds[i], HIGH);
    delay(250);

    digitalWrite(leds[i], LOW);
  }

  tone(PIN_BUZZER, 1500, 150);

  delay(300);
}

void setup() {

  pinMode(PIN_SENSOR, INPUT);

  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_AMARELO, OUTPUT);
  pinMode(PIN_VERMELHO, OUTPUT);

  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BOTAO, INPUT_PULLUP);

  Serial.begin(9600);

  lcd.begin(16, 2);

  autoteste();

  Serial.println(
    "NEXORENDER - MONITORAMENTO DO CPD"
  );

  Serial.println(
    "Normal: abaixo de 28 C"
  );

  Serial.println(
    "Atencao: de 28 a menos de 32 C"
  );

  Serial.println(
    "Critico: a partir de 32 C"
  );
}

void loop() {

  unsigned long agora = millis();

  bool botaoAtual = digitalRead(PIN_BOTAO);

  if (botaoAnterior == HIGH &&
      botaoAtual == LOW &&
      (estado == CRITICO || estado == FALHA) &&
      !silenciado) {

    silenciado = true;
    inicioSilencio = agora;

    noTone(PIN_BUZZER);
  }

  botaoAnterior = botaoAtual;

  if (silenciado &&
      agora - inicioSilencio >= SILENCIO_MS) {

    silenciado = false;
  }

  if (agora - ultimaLeitura < INTERVALO_MS) {
    return;
  }

  ultimaLeitura = agora;

  int leitura = analogRead(PIN_SENSOR);

  float volts = leituraParaTensao(leitura);

  float tAtual = tensaoParaCelsius(volts);

  float tMedia;

  int anterior = estado;

  if (!sensorValido(volts)) {

    estado = FALHA;
    tMedia = tAtual;

  } else {

    tMedia = mediaMovel(tAtual);

    if (tAtual < tMin) {
      tMin = tAtual;
    }

    if (tAtual > tMax) {
      tMax = tAtual;
    }

    estado = classificar(tAtual);
  }

  if (estado != anterior) {
    silenciado = false;
  }

  atualizarSaidas(tAtual, tMedia);

  enviarSerial(tAtual, tMedia);
}
