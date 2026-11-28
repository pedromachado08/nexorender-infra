# Arquitetura de Computadores

## Estações de trabalho

| Perfil | Qtd | Setores | Configuração |
|---|---|---|---|
| WS-3D | 33 | Modelagem, texturização, render, pós-produção, showroom | Ryzen 9 9950X, 96 GB DDR5, RTX 5080 16 GB, NVMe 2 TB + 4 TB, fonte 1000 W 80+ Gold, monitores 27" 4K e 24" |
| DT-CORP | 16 | Recepção, marketing, administrativo, RH, TI | Core Ultra 5, 16 GB, SSD 512 GB, TPM 2.0, monitor 24" |
| NB-CORP | 12 | Comercial, gestão de projetos, diretoria | Notebook 14" Core Ultra 5/7, 16 GB, SSD 512 GB, dock e monitor 24" |

Compatibilidade: plataforma AM5 com DDR5; fonte ATX 3.1 de 1000 W para pico de ~700 W da WS-3D; TPM 2.0 em todas as máquinas para Windows 11 e BitLocker; Blender/Cycles nas estações (Windows) e na render farm (Linux) com GPUs NVIDIA.

## Servidores

| Servidor | Modelo | Configuração | Função |
|---|---|---|---|
| HV01, HV02 | Dell PowerEdge R760 | 2x Xeon Silver 4509Y (16 núcleos), 256 GB, 2x 480 GB M.2, 4x SSD 3,84 TB, 2x 25GbE | Cluster Proxmox VE |
| STG01 | Dell PowerEdge R760xd2 | 128 GB, 12x HDD 16 TB, 2x SSD 1,92 TB, 2x 25GbE | Armazenamento de projetos (TrueNAS SCALE) |
| BKP01 | Dell PowerEdge R760xs | 64 GB, 8x HDD 20 TB, 2x SSD 480 GB, unidade LTO-9 | Backup (Proxmox Backup Server) |
| RND-01..04 | Rack 4U | Ryzen 9 9950X, 128 GB, RTX 5090 32 GB, fonte 1300 W | Render farm (Ubuntu + Blender + Flamenco) |

## RAID

| Arranjo | Nível | Discos | Capacidade útil | Tolerância |
|---|---|---|---|---|
| Boot HV01/HV02/BKP01 | RAID 1 | 2x 480 GB | 0,48 TB | 1 disco |
| VMs HV01/HV02 | RAID 10 (ZFS) | 4x 3,84 TB | 7,68 TB | 1 disco por espelho |
| Projetos STG01 | RAID 6 (ZFS RAIDZ2), 2 grupos | 12x 16 TB | 128 TB | 2 discos por grupo |
| Metadados STG01 | RAID 1 | 2x 1,92 TB | 1,92 TB | 1 disco |
| Backup BKP01 | RAID 6 (ZFS RAIDZ2) | 8x 20 TB | 120 TB | 2 discos |

RAID 10 nas VMs pela menor latência de escrita; RAID 6 nos discos de 16–20 TB pela proteção durante reconstruções longas; ZFS pela verificação de integridade e snapshots.

## Energia

| Indicador | Valor |
|---|---|
| Carga típica / máxima do CPD | 4.915 W / 8.210 W |
| Carga crítica (sem render farm) | 4.210 W |
| Nobreaks do CPD | 2x online 10 kVA (UPS-A e UPS-B), 41% de ocupação no pico |
| Carga térmica máxima | ≈ 28.000 BTU/h → 2x ar-condicionado 36.000 BTU/h (N+1) |
| Racks de andar | Nobreak online 3 kVA |
| Estações | Circuitos dedicados 220 V/20 A, 2 WS-3D por circuito |
| Consumo | ≈ 9.180 kWh/mês ≈ R$ 10.100/mês |

Servidores e core com fontes redundantes, uma em cada nobreak. Nós de render divididos entre UPS-A e UPS-B.

## Custos

| Bloco | Valor (R$) |
|---|---|
| Estações | 1.290.100 |
| Servidores | 686.000 |
| Rede | 594.400 |
| Energia e climatização | 163.000 |
| CFTV, impressão e IoT | 32.000 |
| Licenças de aquisição única | 40.250 |
| **CAPEX total** | **2.805.750** |
| OPEX anual | 541.756 |
| **TCO em 3 anos** | **4.431.019** |
