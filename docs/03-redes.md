# Redes

## Prédio

Quatro andares de 30 m x 20 m, com prumada de telecom no núcleo central e sala de telecom em cada andar. O CPD fica no 1º andar.

| Andar | Setores | Funcionários | Pontos de rede | Switches |
|---|---|---|---|---|
| Térreo | Recepção, comercial, marketing, showroom, reunião | 8 | 30 | SW-T |
| 1º | Administrativo, RH, TI, CPD | 12 | 34 | SW-1 |
| 2º | Modelagem 3D, texturização, review | 20 | 48 | SW-2A, SW-2B |
| 3º | Render, pós-produção, projetos, diretoria | 20 | 50 | SW-3A, SW-3B |
| Total | | 60 | 162 | 6 + core |

Plantas: `diagramas/planta-terreo.png`, `planta-1andar.png`, `planta-2andar.png`, `planta-3andar.png`.

## Topologia

Estrela hierárquica com núcleo colapsado:

- Núcleo: stack de 2 Cisco Catalyst C9300X-24Y.
- Acesso: 6 Cisco Catalyst C9200L-48P-4X, cada um com 2 uplinks de 10G em fibra (LACP).
- Borda: 2 FortiGate 70F em HA com duas operadoras.
- Servidores conectados ao núcleo em 25GbE.

Diagramas: `diagramas/topologia-logica.png`, `topologia-fisica-backbone.png`, `racks-cpd.png`.

## Cabeamento

| Item | Especificação |
|---|---|
| Horizontal | Cat6A U/UTP em eletrocalha, enlace máximo de 90 m |
| Backbone | Fibra multimodo OM4 de 12 fibras pela prumada |
| Pontos | 162, ponto duplo por posição de trabalho |
| Normas | ABNT NBR 16264, NBR 16415, ANSI/TIA-568 e TIA-606 |

## Wi-Fi

8 access points Wi-Fi 7 (2 por andar) com PoE+.

| SSID | VLAN | Segurança | Acesso |
|---|---|---|---|
| NEXO-CORP | 80 | WPA3-Enterprise (802.1X) | Rede interna |
| NEXO-VISITANTE | 90 | WPA2/WPA3-Personal + portal | Internet |
| NEXO-IOT | 110 | WPA2-PSK, oculto | MQTT para MON01 |

## VLANs

| VLAN | Nome | Rede | Uso |
|---|---|---|---|
| 10 | GERENCIA | 10.10.10.0/24 | Switches, APs, iDRAC, nobreaks, hipervisores |
| 20 | SERVIDORES | 10.10.20.0/24 | DC01, DC02, FS01, MON01, BKP01 |
| 30 | ADMINISTRATIVO | 10.10.30.0/24 | Administrativo, RH, projetos, diretoria |
| 40 | COMERCIAL | 10.10.40.0/24 | Recepção, comercial, marketing |
| 50 | PRODUCAO_3D | 10.10.50.0/24 | Workstations |
| 60 | RENDER_STORAGE | 10.10.60.0/24 | STG01, render farm |
| 70 | TI | 10.10.70.0/24 | Equipe de TI |
| 80 | WIFI_CORP | 10.10.80.0/24 | Wi-Fi corporativo |
| 90 | WIFI_VISITANTE | 10.10.90.0/24 | Visitantes |
| 100 | CFTV | 10.10.100.0/24 | Câmeras e NVR |
| 110 | IOT | 10.10.110.0/24 | Sensores do CPD |
| 120 | IMPRESSAO | 10.10.120.0/24 | Multifuncionais |
| 999 | NATIVA_NAO_USADA | – | VLAN nativa dos trunks |

Gateway .1 em cada VLAN, endereços estáticos de .2 a .99 e DHCP de .100 a .250. Plano completo de IPs em `planilhas/`.

## Regras entre VLANs

| Origem | Gerência | Servidores | Administrativo | Produção | Render/Storage | Internet |
|---|---|---|---|---|---|---|
| Administrativo | Não | Sim | Sim | Não | Não | Sim |
| Produção | Não | Sim | Não | Sim | Sim | Sim |
| TI | Sim | Sim | Sim | Sim | Sim | Sim |
| Visitantes | Não | Não | Não | Não | Não | Sim |
| IoT | Não | MON01 | Não | Não | Não | Não |

## Packet Tracer

Topologia: `redes/packet-tracer/topologia-logica-packet-tracer.png`. Núcleo 3650-24PS, switches de acesso 2960-24TT (SW-T, SW-1, SW-2A, SW-2B, SW-3A, SW-3B), R-EDGE e R-ISP em ISR4321, 60 terminais corporativos e 1 notebook visitante.

| Servidor / enlace | Endereço | Serviço |
|---|---|---|
| SRV-DC01 | 10.10.20.10 | DHCP e DNS |
| SRV-MON01 | 10.10.20.30 | Servidor IoT |
| SRV-STG01 | 10.10.60.10 | FTP |
| SRV-RND-01 | 10.10.60.20 | Portal de renderização |
| SRV-INTERNET | 198.51.100.10 | HTTP e DNS externo |
| CORE ↔ R-EDGE | 10.10.255.2 / 10.10.255.1 | /30 |
| R-EDGE ↔ R-ISP | 203.0.113.2 / 203.0.113.1 | /30 |

| Teste | Resultado | Evidência (`evidencias/packet-tracer/`) |
|---|---|---|
| show vlan brief | VLANs criadas | `01-vlans.png` |
| show interfaces trunk | 6 trunks, VLAN nativa 999 | `02-trunks.png` |
| Pools DHCP no SRV-DC01 | Pools por VLAN ativos | `03-dhcp.png` |
| nslookup render.nexorender.local | 10.10.60.20 via 10.10.20.10 | `04-dns.png` |
| PC-PROD-36 → STG01 | Liberado | `05-conectividade.png` |
| PC-PROD-36 → Administrativo | Bloqueado | `06-isolamento-vlan.png` |
| NOTE-CORP-01 → STG01 | Liberado | `07-wifi-corporativo.png` |
| NOTE-GUEST-01 → DC01 | Bloqueado | `08-wifi-visitante-bloqueio.png` |
| NOTE-GUEST-01 → 198.51.100.10 | Liberado | `09-wifi-visitante-internet.png` |
| show ip nat translations | Traduções para 203.0.113.2 | `10-nat.png` |
| show port-security (SW-1 Fa0/17) | Port security ativo | `11-port-security.png` |
