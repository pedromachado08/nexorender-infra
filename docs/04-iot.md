# IoT – Monitoramento de temperatura do CPD

## Tinkercad

Arduino Uno R3 com sensor TMP36, LCD 16x2, LEDs verde, amarelo e vermelho, buzzer e botão.

Link: https://www.tinkercad.com/things/jvlwCxprLYN/editel?sharecode=_9ZOwmPRPAzJn1aPzRgjTLugWnWHWSo5PoMus7_xtPg

| Estado | Faixa | Sinalização |
|---|---|---|
| NORMAL | abaixo de 28 °C | LED verde |
| ATENCAO | 28 °C a menos de 32 °C | LED amarelo |
| CRITICO | 32 °C ou mais | LED vermelho e buzzer |
| FALHA | Tensão do sensor fora de 0,05–1,80 V | LED vermelho piscando e buzzer |

Conversão da leitura: tensão = leitura × 5 / 1024; temperatura = (tensão − 0,5) × 100. A classificação usa a temperatura atual; o LCD mostra a temperatura atual (T) e a média móvel (M). O botão silencia o alarme por 5 minutos.

| Componente | Pino do Arduino |
|---|---|
| TMP36 (Vout) | A0 |
| LCD RS, E, D4, D5, D6, D7 | 12, 11, 5, 4, 3, 2 |
| Buzzer | 6 |
| Botão | 7 |
| LED verde, amarelo, vermelho (220 Ω) | 8, 9, 10 |

Arquivos: `iot/tinkercad/` (código e placa exportada em EAGLE) e `diagramas/iot-ligacoes.png`. Testes automatizados do código: `iot/testes/` (18 testes, resultado em `resultados_testes.txt`).

| Teste | Entrada | Esperado | Obtido | Evidência |
|---|---|---|---|---|
| Circuito | – | Montagem completa | Montagem completa | `evidencias/tinkercad/01-circuito-completo.png` |
| Normal | 24 °C | NORMAL, LED verde | T 24,7 · NORMAL · verde | `02-teste-normal.png` |
| Atenção | 29 °C | ATENCAO, LED amarelo | T 29,1 · ATENCAO · amarelo | `03-teste-atencao.png` |
| Crítico | 35 °C | CRITICO, LED vermelho e buzzer | T 35,9 · CRITICO · vermelho e buzzer | `04-teste-critico.png` |

## Packet Tracer

Sensor de temperatura (IOT-TEMP-CPD), ventilador (IOT-FAN-CPD) e sirene (IOT-ALARM-CPD) conectados ao AP-IOT-CPD (VLAN 110) e registrados no servidor IoT do MON01 (10.10.20.30).

| Regra | Condição | Ação |
|---|---|---|
| VENTILADOR_ON | Temperatura ≥ 28 °C | Ventilador em High |
| VENTILADOR_OFF | Temperatura < 28 °C | Ventilador desligado |
| SIRENE_ON | Temperatura ≥ 32 °C | Sirene ligada |
| SIRENE_OFF | Temperatura < 32 °C | Sirene desligada |

| Teste | Leitura | Ventilador | Sirene | Evidência |
|---|---|---|---|---|
| Regras | – | – | – | `evidencias/packet-tracer/12-iot-conditions.png` |
| Normal | 22,7 °C | Off | Desligada | `13-iot-normal.png` |
| Atenção | 28,4 °C | High | Desligada | `14-iot-atencao.png` |
| Crítico | 34,0 °C | High | Ligada | `15-iot-critico.png` |
