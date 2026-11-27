# ESP32-C3-SuperMini 开发板完整资料手册

本文档整理了 **ESP32-C3-SuperMini** 的核心硬件参数、16 针脚定义、自动浇水项目安全引脚推荐、macOS + Arduino IDE 配置要点以及常见排障方法。

---

## 1. 核心硬件参数

| 参数项 | 规格说明 |
| :--- | :--- |
| **主控芯片** | 乐鑫 Espressif **ESP32-C3**（32 位 RISC-V 单核处理器，最高主频 `160 MHz`） |
| **存储容量** | `4 MB` Flash + `400 KB` SRAM + `384 KB` ROM |
| **无线连接** | **2.4 GHz Wi-Fi 4**（802.11 b/g/n，**不支持 5G Wi-Fi**）+ **Bluetooth 5 (LE)** |
| **物理尺寸** | 约 `22.5 mm × 18 mm`（双排 8 针共 16 针，标准 `2.54 mm` 间距，可直接插面包板） |
| **供电方式** | USB Type-C `5V` 供电，或通过 `5V` / `GND` 引脚外接 5V 供电（板载 3.3V 稳压芯片） |
| **工作电平** | **严格 `3.3V` 逻辑电平**（GPIO 引脚**不耐受 5V 输入**） |
| **板载外设** | 蓝色用户 LED（连在 `GPIO8`，低电平点亮）、`BOOT` 按键（连在 `GPIO9`）、`RST` 复位键、陶瓷贴片天线 |
| **低功耗表现** | 深度睡眠模式（Deep Sleep）电流可低至约 `43 µA` |

> **供电安全红线**：不要在插入 USB Type-C 线的同时，再通过 `5V` 引脚给开发板接入外部 5V 电源，避免电源反灌损坏电脑 USB 口或开发板。

---

## 2. 引脚定义 (Pinout) 与安全使用指南

将开发板 **USB Type-C 接口朝上、芯片面朝向自己** 时，左右两侧各 8 个引脚（不同批次丝印可能略有差异，接线前请以实物板子丝印为准）：

| 左侧引脚（从上到下） | 功能说明 | 右侧引脚（从上到下） | 功能说明 |
| :--- | :--- | :--- | :--- |
| **`5V`** | 5V 电源输入 / USB 5V 输出 | **`GPIO5`** | 数字 IO / PWM / ADC2（**推荐接 MOSFET 控制端**） |
| **`GND`** | 公共地（负极） | **`GPIO6`** | 通用数字 IO / PWM / SPI |
| **`3V3`** | 3.3V 稳压输出（**推荐给土壤传感器供电**） | **`GPIO7`** | 通用数字 IO / PWM / SPI |
| **`GPIO4`** | ADC1_CH4（**推荐接土壤传感器 AOUT**） | **`GPIO8`** | 板载蓝灯（低电平亮）/ I2C SDA / 启动配置脚 |
| **`GPIO3`** | ADC1_CH3 / 通用 IO | **`GPIO9`** | 板载 `BOOT` 键 / I2C SCL / 启动配置脚 |
| **`GPIO2`** | ADC1_CH2 / 启动配置脚 | **`GPIO10`** | 通用数字 IO / PWM / SPI |
| **`GPIO1`** | ADC1_CH1 / 通用 IO | **`GPIO20`** | 硬件串口 `RX` / 通用 IO |
| **`GPIO0`** | ADC1_CH0 / 通用 IO | **`GPIO21`** | 硬件串口 `TX` / 通用 IO |

### 本项目选引脚的 3 个关键规则
1. **模拟传感器必须用 ADC1（`GPIO0 ~ GPIO4`）**：ESP32-C3 的 ADC 为 12 位精度（读数范围 `0 ~ 4095`）。`GPIO0 ~ GPIO4` 属于出厂校准过的 ADC1，开启 Wi-Fi 时也能正常读取；而 `GPIO5` 属于 ADC2，**开启 Wi-Fi 后无法做模拟读取**，因此用 `GPIO4` 接湿度传感器、`GPIO5` 做纯数字输出控制 MOSFET 是最稳妥的组合。
2. **避开启动配置引脚（Strapping Pins）**：`GPIO2`、`GPIO8`、`GPIO9` 在通电瞬间决定芯片的启动模式，不要接容易在开机时把电平拉低的外设，否则可能导致开发板无法正常启动。
3. **单引脚驱动电流有限**：每个 GPIO 只能输出极小电流（适合发控制信号或点亮 LED），**绝对不可直接驱动水泵或电机**。

---

## 3. Arduino IDE (macOS) 标准配置

| 设置项 | 推荐值 | 说明 |
| :--- | :--- | :--- |
| **开发板管理器地址** | `https://espressif.github.io/arduino-esp32/package_index.json` | 在 `Arduino IDE → Settings` 中填入 |
| **开发板支持包** | `esp32 by Espressif Systems` | 不要装错成 `Arduino ESP32 Boards` |
| **开发板型号** | **`Nologo ESP32C3 Super Mini`** 或 **`ESP32C3 Dev Module`** | 选前者会自动启用 USB 串口；选后者必须手动改下一项 |
| **USB CDC On Boot** | **`Enabled`** | **最关键设置**！不开的话串口监视器一片空白 |
| **串口 (Port)** | `/dev/cu.usbmodemxxxx` | macOS 免驱，插入数据线即可识别 |
| **串口监视器波特率** | `115200` | 需与代码中 `Serial.begin(115200)` 一致 |

---

## 4. 常见坑点与排障速查表

| 遇到的问题 | 原因与解决办法 |
| :--- | :--- |
| **插上 Mac 找不到端口** | 90% 是用了**纯充电线**（缺少数据线芯），换一根确认能传数据的 Type-C 线；首次插入时若 macOS 弹窗询问“允许配件连接”，点**允许**。 |
| **上传卡在 `Connecting...` 或失败** | 手动进入下载模式：**按住 `BOOT` 不放 → 短按一下 `RST` → 松开 `BOOT`**，再点上传。上传完成后按一下 `RST` 运行程序。 |
| **程序上传成功，但串口监视器无输出** | 检查 `工具 → USB CDC On Boot` 是否为 **`Enabled`**；确认串口监视器右下角波特率为 `115200`；打开串口后按一下板子上的 `RST` 键。 |
| **连不上家里 Wi-Fi 或信号很弱** | ① ESP32-C3 仅支持 **2.4 GHz Wi-Fi**（连 5G 频段搜不到）；② 部分 SuperMini 陶瓷天线发射功率过高反而失真，可在连接 Wi-Fi 前加一句 `WiFi.setTxPower(WIFI_POWER_8_5dBm);` 改善稳定性。 |
| **空板能跑，接上线就开不了机** | 检查是否误把外设接到了 `GPIO2`、`GPIO8` 或 `GPIO9` 上导致开机电平被拉低，换到 `GPIO4 ~ GPIO7` 即可。 |

---

## 5. 官方参考资料
- [乐鑫官方 ESP32-C3 芯片数据手册 (PDF)](https://documentation.espressif.com/esp32-c3_datasheet_en.pdf)
- [Arduino IDE 官方下载页](https://www.arduino.cc/en/software)
