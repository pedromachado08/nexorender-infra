#include "Arduino.h"
unsigned long g_ms = 0; int g_adc = 0; int g_pins[32] = {0}; int g_btn = HIGH; int g_tone = 0;
SerialMock Serial;
#include "../tinkercad/monitor_temperatura.ino"

static int ok = 0, fail = 0;
#define CHECK(desc, cond) do { if (cond) { ok++; printf("[OK]    %s\n", desc); } else { fail++; printf("[FALHA] %s\n", desc); } } while (0)

int adcPara(float t) { return (int)lround((t / 100.0 + 0.5) * 1024.0 / 5.0); }
void rodar(unsigned long seg) { for (unsigned long i = 0; i < seg * 10; i++) { g_ms += 100; loop(); } }

int main() {
  printf("== Testes unitarios ==\n");
  CHECK("TMP36: 0,75 V = 25,0 C", fabs(tensaoParaCelsius(0.75) - 25.0) < 0.01);
  CHECK("ADC 1023 = 4,995 V", fabs(leituraParaTensao(1023) - 4.995) < 0.01);
  CHECK("Sensor 0,00 V invalido", !sensorValido(0.0));
  CHECK("Sensor 1,90 V invalido", !sensorValido(1.9));
  CHECK("Sensor 0,74 V valido", sensorValido(0.74));
  CHECK("27,9 C -> NORMAL", classificar(27.9) == NORMAL);
  CHECK("28,0 C -> ATENCAO", classificar(28.0) == ATENCAO);
  CHECK("31,9 C -> ATENCAO", classificar(31.9) == ATENCAO);
  CHECK("32,0 C -> CRITICO", classificar(32.0) == CRITICO);

  printf("\n== Teste de integracao ==\n");
  setup();
  g_adc = adcPara(24.0); rodar(3);
  CHECK("24 C: NORMAL e LED verde", estado == NORMAL && g_pins[PIN_VERDE] == HIGH && g_pins[PIN_AMARELO] == LOW && g_pins[PIN_VERMELHO] == LOW);
  CHECK("LCD mostra NORMAL", lcd.l[1] == "NORMAL");
  g_adc = adcPara(29.0); rodar(2);
  CHECK("29 C: ATENCAO e LED amarelo", estado == ATENCAO && g_pins[PIN_AMARELO] == HIGH && g_pins[PIN_VERDE] == LOW);
  CHECK("LCD mostra ATENCAO", lcd.l[1] == "ATENCAO");
  g_adc = adcPara(35.0); rodar(2);
  CHECK("35 C: CRITICO, LED vermelho e buzzer", estado == CRITICO && g_pins[PIN_VERMELHO] == HIGH && g_tone == 1);
  g_btn = LOW; rodar(1); g_btn = HIGH; rodar(2);
  CHECK("Botao silencia o alarme", silenciado && g_tone == 0 && lcd.l[1] == "CRITICO (mudo)");
  g_adc = adcPara(24.0); rodar(2);
  CHECK("Volta a 24 C: NORMAL e alarme rearmado", estado == NORMAL && !silenciado);
  g_adc = 0; rodar(2);
  CHECK("ADC = 0: FALHA", estado == FALHA && lcd.l[0] == "FALHA NO SENSOR");
  CHECK("Serial registra estado", Serial.buf.find("Estado: CRITICO") != std::string::npos);

  printf("\nResultado: %d OK, %d falha(s)\n", ok, fail);
  return fail ? 1 : 0;
}
