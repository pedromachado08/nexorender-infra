# Sistemas Operacionais

## Sistemas

| Equipamento | Sistema |
|---|---|
| Estações (61) | Windows 11 Pro |
| HV01, HV02 | Proxmox VE |
| DC01, DC02, FS01 | Windows Server 2025 Standard |
| MON01, RND-MGR, nós de render | Ubuntu Server 24.04 LTS |
| STG01 | TrueNAS SCALE |
| BKP01 | Proxmox Backup Server |

## Virtualização

Cluster Proxmox VE com HV01 e HV02, QDevice no BKP01, replicação ZFS das VMs a cada 15 minutos e alta disponibilidade.

| VM | Host | vCPU | RAM | Disco | Serviços |
|---|---|---|---|---|---|
| DC01 | HV01 | 4 | 16 GB | 120 GB | AD DS, DNS, DHCP, NPS (RADIUS), CA interna |
| FS01 | HV01 | 4 | 16 GB | 500 GB | Arquivos administrativos, impressão, WSUS |
| MON01 | HV01 | 4 | 16 GB | 200 GB | Zabbix, Grafana, Mosquitto (MQTT), controladora Wi-Fi |
| DC02 | HV02 | 4 | 16 GB | 120 GB | AD DS, DNS, DHCP (failover) |
| RND-MGR | HV02 | 4 | 8 GB | 100 GB | Flamenco Manager |

## Serviços

- Domínio `nexorender.local` com dois controladores (DC01 e DC02).
- DHCP em failover nos DCs para as VLANs internas; DHCP de visitantes no core.
- DNS integrado ao AD.
- Wi-Fi corporativo com WPA3-Enterprise e autenticação 802.1X via NPS.
- Projetos em `\\stg01\projetos`; documentos em `\\fs01\financeiro`, `\\fs01\rh`, `\\fs01\comercial` e `\\fs01\publico`.
- Atualizações via WSUS.
- Monitoramento de servidores, switches, nobreaks e temperatura no Zabbix e Grafana.

## Acessos

Estrutura de OUs por setor e modelo AGDLP: usuários em grupos globais por setor, grupos globais em grupos de domínio local por recurso, permissões aplicadas aos grupos de domínio local.

| Recurso | Produção | Projetos | Diretoria | Comercial | Adm/Fin | RH | TI |
|---|---|---|---|---|---|---|---|
| \\\\stg01\projetos | Leitura/escrita | Leitura | Leitura | Leitura | – | – | Leitura/escrita |
| \\\\fs01\financeiro | – | – | Leitura/escrita | – | Leitura/escrita | – | – |
| \\\\fs01\rh | – | – | – | – | – | Leitura/escrita | – |
| \\\\fs01\comercial | – | – | Leitura/escrita | Leitura/escrita | – | – | – |
| Envio de jobs de render | Sim | – | – | – | – | – | – |
| VPN | – | Sim | Sim | Sim | – | – | Sim |

Contas administrativas separadas para a equipe de TI.

## Segurança

| Camada | Medidas |
|---|---|
| Identidade | Senha mínima de 12 caracteres (16 para administradores), histórico de 12, bloqueio após 5 tentativas, MFA no Microsoft 365 e na VPN |
| Estações | BitLocker, Windows LAPS, Microsoft Defender para Empresas, bloqueio de tela em 10 minutos, bloqueio de USB nas WS-3D |
| Rede | VLANs por função, ACLs entre VLANs, firewall com IPS e filtro web, Wi-Fi de visitantes isolado, port-security e BPDU guard |
| Servidores | Gerência acessível apenas pela VLAN de TI, SSH, atualizações mensais |
| Física | Controle de acesso ao CPD, câmeras e sensor de temperatura |

## Backup

| Dado | Método | Frequência | Retenção | Destino | RPO / RTO |
|---|---|---|---|---|---|
| VMs | Proxmox Backup Server | Diário | 14 dias, 8 semanas, 12 meses | BKP01 e nuvem S3 | 24 h / 2 h |
| Projetos | Snapshots ZFS | De hora em hora | 48 h e 30 dias | STG01 | 1 h / 15 min |
| Projetos | Replicação ZFS | Diário | 60 dias | BKP01 | 24 h / 4 h |
| Projetos | Fita LTO-9 | Semanal e mensal | 5 semanas, 12 meses, 5 anos | Cofre externo | 7 dias / 24 h |
| E-mail e OneDrive | Backup do Microsoft 365 | Contínuo | 1 ano | Nuvem | 1 h / 4 h |
| Configurações de rede | Cópia automática | Diário | Ilimitado | MON01 e BKP01 | 24 h / 1 h |

Regra 3-2-1-1-0 com teste de restauração mensal.

## Licenças

| Item | Qtd | Modelo |
|---|---|---|
| Windows Server 2025 Standard (16 núcleos) | 4 | 2 por host |
| CAL de usuário Windows Server | 65 | Perpétua |
| Windows 11 Pro | 61 | OEM |
| Microsoft 365 Business Standard | 28 | Assinatura mensal |
| Microsoft 365 Business Basic | 32 | Assinatura mensal |
| Microsoft Defender para Empresas | 60 | Assinatura mensal |
| Autodesk 3ds Max | 10 | Assinatura anual |
| Adobe Creative Cloud Pro | 8 | Assinatura mensal |
| Adobe Substance 3D Collection | 4 | Assinatura mensal |
| Proxmox, TrueNAS, Ubuntu, Blender, Flamenco, Zabbix, Grafana, Mosquitto | – | Software livre |
