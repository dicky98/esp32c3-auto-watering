# ESP32 全系列芯片与外设接口完整调研报告

> **调研口径与时间**：本报告整理截至 **2026 年 12 月**，数据核对自乐鑫（Espressif）官方芯片数据手册、产品选型指南及 `espressif/esp-idf` 源码（`soc_caps.h` / `esp_hal_*` 硬件定义），覆盖 ESP32 全系列 **6 大分支共 14 款 SoC**，重点聚焦外设接口架构、能力差异与工程选型指南。

---

## 一、ESP32 全系列家族谱系与核心定位总览

ESP32 产品线已从 2016 年初代 Xtensa 架构演进为覆盖**超低成本 IoT、低功耗 Mesh、无线多媒体/边缘 AI、无无线高性能 MCU、以及 Wi-Fi 6E 无线协处理器**的完整矩阵，且新架构已全面转向乐鑫自研 **32-bit RISC-V**。

| 系列分支 | 芯片型号 | 定位 | CPU 架构与主频 | LP / ULP 协处理器 | 片上 SRAM | 外部 PSRAM | 无线连接能力 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **经典** | **ESP32** | 初代全能经典 | Xtensa LX6 双核 240 MHz | ULP-FSM (8 MHz) | 520 KB | 支持 (QSPI) | 2.4G Wi-Fi 4 + 经典蓝牙 + BLE 4.2 |
| **S 系列**<br>*(高性能无线 MCU)* | **ESP32-S2** | 单核 Wi-Fi + USB + HMI | Xtensa LX7 单核 240 MHz | ULP-FSM + ULP-RISC-V | 320 KB | 支持 (QSPI/OSPI) | 2.4G Wi-Fi 4 *(无蓝牙)* |
| | **ESP32-S3** | 主力 AIoT / 音视频 HMI | Xtensa LX7 双核 240 MHz *(PIE/SIMD)* | ULP-FSM + ULP-RISC-V | 512 KB | 支持 (QSPI/OSPI) | 2.4G Wi-Fi 4 + BLE 5.0 |
| | **ESP32-S31** | **新一代全协议无线旗舰** | RISC-V 双核 320 MHz *(FPU + 128-bit SIMD + Sv32 MMU)* | LP RISC-V 核 | 512 KB | 支持 *(250 MHz 8-bit DDR, 合封 16/32 MB)* | 2.4G Wi-Fi 6 + **BLE 5.4 (LE Audio) + 经典蓝牙** + 802.15.4 (Thread 1.4/Zigbee 3.0) |
| **C 系列**<br>*(高性价比 RISC-V 无线)* | **ESP32-C2**<br>*(ESP8684)* | 极致成本 / ESP8266 接班 | RISC-V 单核 120 MHz | 无 | 272 KB | 不支持 | 2.4G Wi-Fi 4 + BLE 5.0 |
| | **ESP32-C3**<br>*(含 ESP8685)* | 主流高性价比 Wi-Fi + BLE | RISC-V 单核 160 MHz | 无 | 400 KB | 不支持 | 2.4G Wi-Fi 4 + BLE 5.0 |
| | **ESP32-C6** | 2.4G Wi-Fi 6 + Matter 多协议 | RISC-V 单核 160 MHz | LP RISC-V (20 MHz) | 512 KB (+16 KB LP) | 不支持 | 2.4G Wi-Fi 6 + BLE 5.0 + 802.15.4 |
| | **ESP32-C61** | **高性价比 Wi-Fi 6 + PSRAM** | RISC-V 单核 160 MHz | 无 | 320 KB | 支持 *(合封 QSPI 120 MHz)* | 2.4G Wi-Fi 6 + BLE 5.0 *(无 802.15.4)* |
| | **ESP32-C5** | **首款双频 (2.4/5G) Wi-Fi 6** | RISC-V 单核 240 MHz | LP RISC-V (40 MHz) | 384 KB (+16 KB LP) | 支持 | **2.4/5 GHz 双频 Wi-Fi 6** + BLE 5.0 + 802.15.4 |
| **H 系列**<br>*(超低功耗本地控/无 Wi-Fi)* | **ESP32-H2** | 经典 Zigbee/Thread + BLE | RISC-V 单核 96 MHz | 无 | 320 KB (+4 KB LP) | 不支持 | BLE 5.0 + 802.15.4 *(无 Wi-Fi)* |
| | **ESP32-H21** | H2 节能升级 *(内置 DC-DC)* | RISC-V 单核 96 MHz | 无 | 320 KB | 不支持 | BLE 5.0 + 802.15.4 *(最高 20 dBm TX)* |
| | **ESP32-H4** | **双核 BLE 5.4/LE Audio + HMI** | RISC-V 双核 96 MHz *(FPU + DSP)* | 低功耗模式 + 内置 DC-DC | 384 KB | 支持 *(合封/外挂)* | **BLE 5.4 (过 6.0 认证, LE Audio/AoA·AoD)** + 802.15.4 |
| **P 系列**<br>*(无无线高性能 MCU)* | **ESP32-P4** | **旗舰多媒体/视觉/边缘计算** | RISC-V 双核 400 MHz *(v1.3 默认 360 MHz; FPU + PIE)* | LP RISC-V (40 MHz) | 768 KB (+32 KB LP + 8 KB TCM) | 支持 *(合封 16/32 MB HPI/OPI)* | **无无线** *(可通过 SDIO/SPI/UART 挂载 C/S/E 系列)* |
| **E 系列**<br>*(无线协处理器)* | **ESP32-E22** | **三频 Wi-Fi 6E 无线协处理器 (RCP)** | RISC-V 双核 500 MHz | 无 *(Host 协同)* | 1 MB | 无 *(Host 架构)* | **2.4/5/6 GHz 三频 Wi-Fi 6E (2×2 MIMO, 2.4 Gbps) + 经典蓝牙 + BLE 5.4 (过 6.0 认证)** |

---

## 二、外设接口全矩阵深度对比

> **计数口径说明**（避免数据手册与驱动混淆）：
> - **SPI**：所有芯片内部均保留 `SPI0/SPI1` 用于连接片内/片外 Flash 和 PSRAM；下表特别标出**用户可用通用 SPI（GP-SPI，即 SPI2/SPI3）数量**及低功耗 `LP-SPI`。
> - **GPIO**：括号内为低功耗域 `LP/RTC GPIO` 数量；带合封 SiP Flash 的封装通常会减少 6~9 个引出引脚。

### 矩阵 A：基础数字通信总线（GPIO / UART / I2C / I3C / SPI / I2S）

| 芯片型号 | GPIO 总数 *(LP/RTC)* | UART *(HP + LP / 最高波特率)* | I2C *(HP + LP / 从机)* | I3C | 通用 GP-SPI *(含位宽 / LP-SPI)* | I2S *(音频特性)* |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **ESP32** | 34 可用 *(18 RTC)*<br>*(34~39 仅输入)* | 3 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **2** *(Quad)* | **2** *(PDM 收发, APLL, 兼 I80/DVP)* |
| **ESP32-S2** | 43 *(22 RTC)*<br>*(GPIO46 仅输入)* | 2 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **2** *(支持 Octal)* | **1** *(APLL, 兼 I80/DVP, **无 PDM/TDM**)* |
| **ESP32-S3** | 45 *(22 RTC)* | 3 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **2** *(支持 Octal)* | **2** *(PDM 收发, TDM)* |
| **ESP32-S31** | **60** *(8 LP)* | **4 HP + 1 LP** *(5 Mbps)* | **2 HP + 1 LP** *(HP 主/从)* | — | **2** *(支持 Octal)* **+ 1 LP-SPI** | **2** *(PDM, TDM, APLL, **ASRC, 硬件蓝牙音频同步**)* |
| **ESP32-C2** | 14~21 *(0 RTC)* | 2 HP ***(最高 2.5 Mbps)*** | 1 HP ***(仅主机, 无从机)*** | — | **1** *(Quad)* | **无** |
| **ESP32-C3** | 22 *(0 RTC)* | 2 HP *(5 Mbps)* | 1 HP *(主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-C5** | 29 *(7 LP)* | **2 HP + 1 LP** *(5 Mbps)* | **1 HP + 1 LP** *(HP 主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-C6** | 22~31 *(8 LP)* | **2 HP + 1 LP** *(5 Mbps)* | **1 HP + 1 LP** *(HP 主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-C61** | 30 *(7 LP)* | **3 HP** *(5 Mbps)* | 1 HP *(主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-H2** | 19~28 *(8 LP)* | 2 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-H21** | 19~26 *(7 LP)* | 2 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **1** *(Quad)* | **1** *(PDM 收发, TDM)* |
| **ESP32-H4** | 40 *(6 LP)* | 2 HP *(5 Mbps)* | 2 HP *(主/从)* | — | **2** *(Quad)* | **1** *(PDM, TDM, **ASRC**)* |
| **ESP32-P4** | **55** *(16 LP)* | **5 HP + 1 LP** *(5 Mbps)* | **2 HP + 1 LP** *(HP 主/从)* | **1 Master** *(SDR)* | **2** *(支持 Octal)* **+ 1 LP-SPI** | **3 HP + 1 LP** *(PDM, TDM, APLL, **LP-I2S 硬件 VAD**)* |
| **ESP32-E22** | 41 芯片 / 20 M.2模组 | 调试/控制串口 *(RCP 架构)* | — *(非通用 MCU)* | — | — *(Host 控制架构)* | — |

---

### 矩阵 B：高速主机接口、有线网络与工业总线（USB / SDIO / 以太网 / PCIe / CAN）

| 芯片型号 | USB OTG | USB Serial/JTAG | SDIO / SDMMC | 以太网 EMAC | PCIe | TWAI (CAN 总线) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **ESP32** | — | — | **Host** *(2槽, 1/4/8-bit)* + **Slave 2.0** | **10/100 Mbps** *(RMII / MII)* | — | 1 × CAN 2.0 |
| **ESP32-S2** | **1 × USB 2.0 FS** *(12 Mbps)* | — | — | — | — | 1 × CAN 2.0 |
| **ESP32-S3** | **1 × USB 2.0 FS** *(12 Mbps)* | **支持** *(共用 PHY)* | **Host 3.0** *(2槽, 1/4/8-bit)* | — | — | 1 × CAN 2.0 |
| **ESP32-S31** | **1 × USB 2.0 HS** *(480 Mbps, 内置 UTMI PHY)* | **支持** *(独立引脚)* | **Host 3.0** *(2槽, 1/4-bit)* | **10/100/1000 Mbps** *(RGMII/RMII + IEEE 1588v2 PTP)* | — | **2 × CAN FD** |
| **ESP32-C2** | — | — | — | — | — | — |
| **ESP32-C3** | — | **支持** | — | — | — | 1 × CAN 2.0 |
| **ESP32-C5** | — | **支持** | **Slave 2.0** | — | — | **2 × CAN FD** |
| **ESP32-C6** | — | **支持** | **Slave 2.0** | — | — | 2 × CAN 2.0 |
| **ESP32-C61** | — | **支持** | **Slave 2.0** | — | — | — |
| **ESP32-H2** | — | **支持** | — | — | — | 1 × CAN 2.0 |
| **ESP32-H21** | — | **支持** | **Slave** | — | — | 1 × CAN 2.0 |
| **ESP32-H4** | **1 × USB 2.0 FS** *(12 Mbps)* | **支持** | — | — | — | **1 × CAN FD** |
| **ESP32-P4** | **2 个**：**1 × USB 2.0 HS** *(480 Mbps)* + **1 × USB 2.0 FS** *(12 Mbps)* | **支持** | **Host 3.0** *(2槽, 1/4/8-bit)* | **10/100 Mbps** *(RMII/MII + IEEE 1588v2 PTP)* | — | **3 × CAN 2.0** |
| **ESP32-E22** | **USB 2.0** *(Host 接口)* | — | **SDIO 3.0** *(Host 通信)* | — | **PCIe 2.1** | — |

---

### 矩阵 C：PWM、电机控制、脉冲计数、并行 IO 与智能 DMA/联动外设

| 芯片型号 | LEDC PWM *(通道 / 位宽)* | MCPWM *(组数)* | PCNT *(脉冲计数单元)* | RMT *(通道配置)* | PARLIO *(通用并行 IO)* | DMA 架构 *(GDMA 通道对)* | ETM / Bit Scrambler / CORDIC |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **ESP32** | **16** *(8 HS + 8 LS, 20-bit)* | 2 组 *(6路互补)* | **8 单元** | 8 *(全双向可配)* | — | 外设专用 DMA *(非 GDMA)* | — |
| **ESP32-S2** | 8 *(14-bit)* | — | 4 单元 | 4 *(全双向可配)* | — | 外设专用 DMA | — |
| **ESP32-S3** | 8 *(14-bit)* | 2 组 | 4 单元 | 8 *(4 TX + 4 RX, 含 DMA)* | — | AHB GDMA *(5 对)* | — |
| **ESP32-S31** | **16** *(2 组×8, 20-bit)* | **4 组** *(12路互补)* | **8 单元** *(2 组×4)* | 8 *(4 TX + 4 RX, 含 DMA)* | **16-bit** *(支持 I80 LCD)* | **AHB (5对) + AXI (3对) + 2D-DMA + LP-DMA** | **ETM + Bit Scrambler + CORDIC** |
| **ESP32-C2** | 6 *(14-bit)* | — | — | — | — | AHB GDMA *(1 对)* | — |
| **ESP32-C3** | 6 *(14-bit)* | — | — | 4 *(2 TX + 2 RX)* | — | AHB GDMA *(3 对)* | — |
| **ESP32-C5** | 6 *(20-bit)* | 1 组 | 4 单元 | 4 *(2 TX + 2 RX)* | **8-bit** *(支持 LCD)* | AHB GDMA | **ETM + Bit Scrambler** |
| **ESP32-C6** | 6 *(20-bit)* | 1 组 | 4 单元 | 4 *(2 TX + 2 RX)* | **16-bit** | AHB GDMA *(3 对)* | **ETM** |
| **ESP32-C61** | 6 *(20-bit)* | — | — | — | — | AHB GDMA | **ETM** |
| **ESP32-H2** | 6 *(20-bit)* | 1 组 | 4 单元 | 4 *(2 TX + 2 RX)* | **8-bit** *(支持 LCD)* | AHB GDMA *(3 对)* | **ETM** |
| **ESP32-H21** | 6 *(20-bit)* | 1 组 | 4 单元 | 4 *(2 TX + 2 RX)* | **8-bit** *(支持 LCD)* | AHB GDMA *(3 对)* | **ETM** |
| **ESP32-H4** | 8 *(20-bit)* | **2 组** | 4 单元 | 4 *(2 TX + 2 RX)* | **8-bit** *(支持 I80 LCD)* | AHB GDMA | **ETM** |
| **ESP32-P4** | 8 *(20-bit)* | 2 组 | 4 单元 | 8 *(4 TX + 4 RX, 含 DMA)* | **16-bit** *(支持 I80 LCD)* | **AHB (3对) + AXI (3对) + 2D-DMA** | **ETM + Bit Scrambler** |

> 注：`ESP32-E22` 为纯无线协处理器（RCP），不面向通用 MCU 控制外设开发，故矩阵 C/D 不单列。

---

### 矩阵 D：多媒体视觉/显示接口与模拟/传感外设

| 芯片型号 | 显示接口 (LCD) | 摄像头接口 (CAM) | 硬件图像/视频加速 | SAR ADC *(单元 / 总通道 / 特性)* | DAC | SDM *(Σ-Δ调制)* | 电容触摸 *(通道 / 硬件代际)* | 模拟比较器 | 片内温度传感器 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **ESP32** | I2S 并行 I8080 *(8/16-bit)* | I2S DVP *(8/16-bit)* | — | 2 单元 / **18 ch** *(12-bit, ADC2 与 Wi-Fi 冲突)* | **2 × 8-bit** | 支持 | **10 ch** *(v1)* | — | *(旧版非标, 不推荐)* |
| **ESP32-S2** | I2S 并行 I8080/6800 *(8/16/24-bit)* | I2S DVP *(8/16-bit)* | — | 2 单元 / **20 ch** *(RTC 13-bit / Digi 12-bit)* | **2 × 8-bit** | 支持 | **14 ch** *(v2, 防水/接近)* | — | 支持 |
| **ESP32-S3** | **LCD_CAM**：8~16-bit **RGB** / I8080 / 6800 | **LCD_CAM**：8~16-bit **DVP** | — *(靠 PIE/SIMD 软加速)* | 2 单元 / **20 ch** *(12-bit, 带仲裁)* | — | 支持 | **14 ch** *(v2, 防水/接近)* | — | 支持 |
| **ESP32-S31** | **LCD_CAM**：8~**24-bit RGB** / I8080 / 6800 + PARLIO | **LCD_CAM**：8~16-bit **DVP** | **JPEG 编解码 + PPA + 2D-DMA** | 2 单元 / **16 ch** *(**硬件差分**, 过采样最高 **17-bit**)* | **2 × 12-bit** *(支持高速 10-bit 模式)* | 支持 | **14 ch** *(v3)* | 支持 | 支持 |
| **ESP32-C2** | 仅 SPI | — | — | 1 单元 / **5 ch** *(12-bit, **无 DMA 连续采样**)* | — | — | — | — | 支持 |
| **ESP32-C3** | 仅 SPI | — | — | 2 单元 / **5+1 ch** *(12-bit, ADC2 不推荐连续用)* | — | 支持 | — | — | 支持 |
| **ESP32-C5** | SPI / 8-bit PARLIO | — | — | 1 单元 / **6 ch** *(12-bit)* | — | 支持 | — | 支持 | 支持 |
| **ESP32-C6** | SPI / 16-bit PARLIO | — | — | 1 单元 / **7 ch** *(12-bit)* | — | 支持 | — | — | 支持 |
| **ESP32-C61** | 仅 SPI | — | — | 1 单元 / **4 ch** *(12-bit)* | — | — | — | 支持 | 支持 |
| **ESP32-H2** | SPI / 8-bit PARLIO | — | — | 1 单元 / **5 ch** *(12-bit)* | — | 支持 | — | 支持 | 支持 |
| **ESP32-H21** | SPI / 8-bit PARLIO | — | — | 1 单元 / **5 ch** *(12-bit)* | — | 支持 | — | 支持 | 支持 |
| **ESP32-H4** | SPI / 8-bit PARLIO *(I80)* | — | — | 1 单元 / **5 ch** *(12-bit)* | — | 支持 | **15 ch** *(v3)* | 支持 | 支持 |
| **ESP32-P4** | **MIPI-DSI (2-lane, 1080p)** + **LCD_CAM** *(RGB/I8080)* + PARLIO | **MIPI-CSI (2-lane, 1080p)** + **DVP** | **ISP + H.264 编码 (1080p@30) + JPEG + PPA + 2D-DMA** | 2 单元 / **14 ch** *(12-bit + LP-ADC)* | — | 支持 | **14 ch** *(v3)* | 支持 | 支持 |

---

## 三、核心外设架构深度剖析与工程避坑要点

### 1. IO MUX 与 GPIO 交换矩阵（GPIO Matrix）：为什么 ESP32 走线极其自由，但有边界？
ESP32 全系列最核心的硬件优势是 **GPIO 交换矩阵**：大多数中低速数字外设（UART、I2C、I2S、RMT、LEDC、MCPWM、PCNT、TWAI、中低速 SPI）可**任意映射到绝大多数空闲 GPIO**，大幅降低 PCB 布局难度。
但以下两类信号**不能（或不建议）走 GPIO 矩阵**：
- **强制硬绑定 IO MUX / 专用物理引脚**：所有模拟外设（**ADC、DAC、Touch、模拟比较器**）、**USB OTG DP/DM**、**USB Serial/JTAG**、**MIPI-CSI/DSI**、**SDIO 3.0（如 S31 的 Card1/Card2）**、**高速以太网 RGMII/RMII（S31 的两套固定引脚组）**、**SPI0/1（Flash/PSRAM 总线）**、以及外部物理 JTAG。
- **高频时序降级注意**：通用 SPI（SPI2）走 IO MUX 直连引脚时最高可达 **80 MHz**；改走 GPIO 矩阵重映射时因增加输入/输出延迟，稳定主频通常会降至 **26~40 MHz**。
- **引脚可用性陷阱**：
  - 初代 `ESP32` 的 `GPIO34~39` **仅支持输入**，且**没有内部上下拉电阻**；`ESP32-S2` 的 `GPIO46` 同样仅输入。
  - 各芯片均有 3~5 个 **Strapping（启动配置）引脚**，上电瞬间电平决定启动模式与 Flash 电压（1.8V / 3.3V），硬件设计中切忌被外部强上下拉干扰。

### 2. USB 接口能力的四级分化
选型时最容易踩坑的是把 **USB Serial/JTAG** 误认为 **USB OTG**：
1. **无原生 USB**：`ESP32`、`ESP32-C2`（需外挂 CP2102/CH340/CH343 等 USB 转串口芯片）。
2. **仅内置 USB Serial/JTAG（12 Mbps，固定 CDC+JTAG）**：`ESP32-C3 / C5 / C6 / C61 / H2 / H21`。插 USB 线即可免外置芯片完成烧录、串口日志和 JTAG 调试，但**不能**枚举为 U 盘（MSC）、HID 键盘鼠标、UAC 音频或作为 USB Host 接外设。
3. **USB 2.0 Full-Speed OTG（12 Mbps，支持 Host/Device）**：`ESP32-S2`、`ESP32-S3`、`ESP32-H4`。其中 `S3` 和 `H4` 同时带 USB Serial/JTAG（`S3` 共用同一对 D+/D- PHY，需软件切换）。
4. **USB 2.0 High-Speed OTG（480 Mbps，内置 UTMI PHY）**：`ESP32-P4`（**独有双 OTG**：1 路 HS + 1 路 FS，另加 1 路独立 Serial/JTAG，共 3 个 USB 控制器）与 `ESP32-S31`（1 路 HS OTG + 1 路独立 Serial/JTAG）。适合 UVC 摄像头、高速音频接口、大容量存储或 USB 网卡。

### 3. 显示与视觉多媒体的三代架构演进
- **第一代（I2S 复用并行口）**：`ESP32`、`ESP32-S2` 无独立显示控制器，靠 I2S 的 LCD/Camera 模式模拟 8/16-bit I8080 屏或 DVP 摄像头，无法直接驱动 RGB 屏。
- **第二代（独立 LCD_CAM）**：`ESP32-S3` 首次集成独立 `LCD_CAM` 外设，可直接通过 GDMA + PSRAM 驱动 8~16-bit **Parallel RGB 屏**（常见 480×480 / 800×480）及 DVP 摄像头，但缺少硬件图形加速，旋转/混合依赖 CPU SIMD。
- **第三代（完整多媒体与视频引擎）**：
  - **`ESP32-P4`**：全系列唯一集成 **2-lane MIPI-DSI + 2-lane MIPI-CSI + 硬件 ISP + H.264 编码器（1080p@30fps）** 的芯片，并配备 **JPEG 编解码器 + PPA（像素处理加速器：缩放/旋转/混叠）+ 2D-DMA**，可流畅驱动 7~10 寸 1080p 屏幕和高清网络摄像头。
  - **`ESP32-S31`**：作为带全协议无线的多媒体旗舰，集成 **24-bit RGB / I8080 / 16-bit DVP** 以及 **JPEG 编解码器 + PPA + 2D-DMA**（无 MIPI/ISP/H.264，但自带 Wi-Fi 6 + 千兆以太网 + 250 MHz DDR PSRAM，非常适合带屏智能中控、AI 语音音箱和可视化网关）。
  - **轻量并行屏新玩法（PARLIO）**：`ESP32-C5 / H2 / H21 / H4` 虽无 `LCD_CAM`，但配备的 **PARLIO 并行 IO** 支持经 GDMA 驱动 8-bit I8080 并口屏（`C6/P4/S31` 更达 16-bit），使低成本或无 Wi-Fi 遥控器芯片（如 `ESP32-H4`）也能流畅推屏。

### 4. 有线网络（Ethernet）、SDIO 与高速互联（PCIe）
- **以太网 EMAC**：
  - `ESP32` 与 `ESP32-P4` 为 **10/100 Mbps**（RMII/MII，需外接 PHY 如 IP101G/LAN8720；`P4` 额外支持 **IEEE 1588v2 PTP** 硬件时间戳）。
  - **`ESP32-S31`** 是全系唯一原生支持 **10/100/1000 Mbps 千兆以太网（RGMII/RMII + IEEE 1588v2 PTP + 休眠唤醒）** 的芯片（可外接 RTL8211 等千兆 PHY）。
  - 其他芯片若需以太网，只能通过 GP-SPI 外挂 W5500 / DM9051 等 SPI 以太网芯片。
- **SDIO Host vs SDIO Slave**：
  - **SDIO Host**（插 TF 卡 / 外挂高速无线模块）：`ESP32`、`ESP32-S3`、`ESP32-P4`（三者均支持至 8-bit eMMC/SDMMC，2 卡槽）以及 `ESP32-S31`（SDIO 3.0，4-bit，2 卡槽）。
  - **SDIO Slave**（自身作为无线网卡/协处理器被主控挂载，如搭配 `ESP32-P4` 或 Linux 主控跑 `ESP-Hosted`）：`ESP32`、`ESP32-C5`、`ESP32-C6`、`ESP32-C61`、`ESP32-H21`，以及支持 **SDIO 3.0 + PCIe 2.1** 的三频 Wi-Fi 6E 协处理器 **`ESP32-E22`**。

### 5. 工业控制、低功耗外设与新一代智能硬件引擎
- **CAN 2.0 → CAN FD**：旧款及 `P4` 的 TWAI 仅兼容 CAN 2.0（ISO 11898-1），而新一代 **`ESP32-C5`（2路）**、**`ESP32-H4`（1路）**、**`ESP32-S31`（2路）** 原生升级支持 **CAN FD**（注意：所有 ESP32 的 TWAI 均为控制器，需外接 TJA1050/SN65HVD230/TCAN1044 等物理层收发器）。
- **MIPI I3C**：目前仅 **`ESP32-P4`** 配备 1 路 I3C Master（向下兼容 I2C，支持高速 SDR 与带内中断 IBI），适合连接新一代高精度 IMU 和传感器集群。
- **模拟外设的关键代际变化**：
  - **ADC 演进**：初代 `ESP32` 的 ADC2 开启 Wi-Fi 时无法使用，且非线性较明显；`C2` 无 ADC DMA 连续采集；新一代 **`ESP32-S31`** 跨越式升级为**硬件差分 SAR ADC + 过采样最高 17-bit**，满足精密测量与工业传感需求。
  - **DAC 的消失与回归**：`ESP32` 和 `ESP32-S2` 具备双路 8-bit DAC，随后 `S3 / C / H / P4` 全部取消了真实 DAC（只能用 SDM 或 LEDC 经 RC 滤波模拟）；直到 **`ESP32-S31`** 重新回归并大幅升级为 **双路 12-bit DAC（支持高速 10-bit 模式）**。
  - **模拟比较器（Analog Comparator）**：`C5 / C61 / H2 / H21 / H4 / P4 / S31` 新增片上模拟比较器，可直接用于无刷电机（BLDC）反电动势过零检测、电源过压/欠压硬件触发。
- **新一代免 CPU 干预机制**：
  - **ETM（Event Task Matrix，事件任务矩阵）**：`C5 / C6 / C61 / H2 / H21 / H4 / P4 / S31` 均配备。允许外设硬件事件（如 GPIO 边沿、定时器比较、模拟比较器翻转）直接触发另一外设任务（如启动 ADC 采样、翻转 GPIO、触发 LEDC），实现纳秒级零 CPU 唤醒联动。
  - **Bit Scrambler（位流重组器）**：`C5 / P4 / S31` 新增，嵌在 DMA 通道上，通过微型指令引擎与查表实现数据端序转换、位插入/剔除、自定义协议波形合成或实时查表校正，不占用 CPU 算力。
  - **LP Core + LP 专属外设**：`C6 / C5 / P4 / S31` 配备独立低功耗 RISC-V 核及 **LP UART / LP I2C**（`P4` 与 `S31` 还带 **LP SPI**，`P4` 独带支持硬件语音活动检测的 **LP I2S VAD**），可在主核深度睡眠下自主轮询传感器或监听语音唤醒，大幅降低待机功耗。
  - **硬件音频与数学协处理**：`H4` 与 `S31` 集成 **ASRC（异步采样率转换器）** 以匹配蓝牙 LE Audio 同步音频流；`S31` 独有 **硬件 CORDIC 引擎**，直接加速电机 FOC 控制中的三角/双曲函数运算。

---

## 四、按外设需求的快速选型对照表

| 你的核心外设 / 场景需求 | 首选型号 | 备选型号 | 选型要点与避坑提示 |
| :--- | :--- | :--- | :--- |
| **极简低成本 Wi-Fi + BLE（开关/插座/透传）** | **ESP32-C3** | **ESP32-C2** *(极限降本)* | C2 无 USB-JTAG、无 I2S/RMT/TWAI、I2C 仅主机、ADC 无 DMA；只要预算允许优先 C3 |
| **2.4G Wi-Fi 6 低成本设备 / 需要 PSRAM** | **ESP32-C61** | **ESP32-C6** *(需 Thread/Zigbee/LP核)* | C61 砍掉了 802.15.4/CAN/RMT/MCPWM/LP 核，但换来了 **PSRAM 支持**和 3 路 HP UART |
| **5 GHz Wi-Fi 抗干扰 / 双频 Matter 节点** | **ESP32-C5** | **ESP32-E22** *(需 6GHz 2.4Gbps 网卡)* | C5 是唯一支持 5 GHz 的独立 MCU，且自带 **2 路 CAN FD** + PSRAM + LP 核 |
| **纯电池供电 Zigbee / Thread / Matter 节点** | **ESP32-H21** | **ESP32-H2** *(成熟量产)* | H21 相比 H2 增加了**内置 DC-DC**、20 dBm 发射功率及 SDIO Slave，电池续航更优 |
| **LE Audio 无线音频 / 带小屏低功耗遥控器** | **ESP32-H4** | **ESP32-S31** *(需 Wi-Fi/强算力)* | H4 带双核 DSP + BLE 5.4/6.0 认证 + **ASRC + USB FS OTG + 15 路触摸 + PSRAM + DC-DC** |
| **高性价比带屏 HMI / 语音交互 / 轻量视觉** | **ESP32-S3** | **ESP32-S31** *(重度升级)* | S3 生态最成熟（ESP-WHO/SR/ADF/LVGL），支持 16-bit RGB/DVP + USB FS OTG + 14 触摸 |
| **多协议全能旗舰（千兆网口 + 全无线 + 24-bit 屏 + 电机/精密采集）** | **ESP32-S31** | **ESP32-P4 + C5/C6** | S31 是目前单芯片集成度天花板：**千兆 EMAC + USB HS + 双 CAN FD + 4 组 MCPWM + 12-bit DAC + 差分 ADC + 60 GPIO + 全无线** |
| **1080p 高清屏 / 高清网络相机 / 双 USB / I3C** | **ESP32-P4** | **ESP32-P4 + C5/C6/E22** | 唯一带 **MIPI-DSI/CSI + ISP + H.264 1080p@30 + 双 USB OTG (HS+FS) + I3C + LP-I2S VAD**；无线需外挂协处理器 |
| **为 Linux/MPU 主控外挂超高速 Wi-Fi 6E + 蓝牙** | **ESP32-E22** | **ESP32-C5** *(低成本双频 SDIO)* | E22 通过 **PCIe 2.1 / SDIO 3.0** 提供三频 2.4 Gbps Wi-Fi 6E 与双模蓝牙 5.4/6.0，专为 RCP 架构设计 |
| **兼容经典蓝牙音箱 (A2DP/SPP) 旧方案** | **ESP32-S31** *(新一代)* | **ESP32** *(低成本存量)* | 除初代 ESP32 外，仅新出的 **ESP32-S31** 与 **ESP32-E22** 重新支持了经典蓝牙（BR/EDR） |
