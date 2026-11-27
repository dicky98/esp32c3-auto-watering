# ESP32-C3 自动浇水装置 (ESP32-C3 Auto Watering)

基于 **ESP32-C3-SuperMini**、**电容式土壤湿度传感器**、**MOSFET 开关模块** 与 **5V 微型潜水泵** 打造的自动浇花装置。面向嵌入式零基础新手，按步骤拆分为 4 个可直接烧录测试的 Arduino 工程。

---

## 目录结构

```text
esp32c3-auto-watering/
├── README.md                              # 项目说明、BOM 与接线表
├── docs/
│   └── esp32_c3_supermini_guide.md        # ESP32-C3-SuperMini 硬件与避坑手册
└── firmware/
    ├── 01_blink_test/                     # 第 1 步：板载蓝灯闪烁 + 串口测试
    ├── 02_sensor_calibration/             # 第 2 步：土壤湿度传感器读数与校准
    ├── 03_mosfet_pump_test/               # 第 3 步：MOSFET 与水泵开关测试
    └── 04_auto_watering/                  # 第 4 步：带防淹死保护的完整自动浇水程序
```

---

## 材料清单 (BOM)

| 部件 | 推荐规格 | 数量 | 备注 |
| :--- | :--- | :---: | :--- |
| 主控板 | **ESP32-C3-SuperMini** | 1 | 建议买已焊好排针版本 |
| 土壤湿度传感器 | **电容式土壤湿度传感器** (v1.2 / v2.0) | 1 | 防腐蚀，不推荐电阻式 |
| 开关模块 | **MOSFET 直流开关模块**（支持 3.3V 触发） | 1 | 静音、无机械磨损 |
| 水泵与水管 | **5V 微型直流潜水泵** + 配套硅胶软管 | 1 套 | 严禁无水长时间干转 |
| 供电与数据线 | Type-C **数据线** + 5V 2A 电源适配器 | 1 套 | 必须是带数据传输功能的线 |
| 实验配件 | 面包板 (400/830 孔) + 杜邦线（公公/公母/母母） | 1 套 | 免焊接原型调试用 |

---

## 硬件接线表

> 接线前请务必**先拔掉 Type-C 电源线**，检查正负极无误后再通电。

| 模块 | 模块引脚 | 连接到 | 说明 |
| :--- | :--- | :--- | :--- |
| **土壤湿度传感器** | `VCC` | ESP32-C3 **`3V3`** | 3.3V 供电，确保模拟输出不超过 ADC 上限 |
| | `GND` | ESP32-C3 **`GND`** | 接面包板公共负极 |
| | `AOUT` | ESP32-C3 **`GPIO4`** | 模拟湿度输入（ADC1，兼容 Wi-Fi） |
| **MOSFET 控制端** | `PWM` / `SIG` / `TRIG` | ESP32-C3 **`GPIO5`** | 高电平导通，低电平关闭 |
| | `GND` | ESP32-C3 **`GND`** | 与 ESP32 共地 |
| **MOSFET 电源端** | `DC+` (`VIN+`) | ESP32-C3 **`5V`** | 水泵 5V 供电（若重启可改独立 5V 电源并共地） |
| | `DC-` (`VIN-`) | ESP32-C3 **`GND`** | 接公共负极 |
| **5V 微型水泵** | 红线 (`+`) | MOSFET **`OUT+`** | 水泵正极 |
| | 黑线 (`-`) | MOSFET **`OUT-`** | 水泵负极 |

---

## 快速上手步骤

1. 阅读 [ESP32-C3-SuperMini 硬件与避坑手册](docs/esp32_c3_supermini_guide.md)，在电脑上安装 **Arduino IDE 2.x** 并配置 `esp32 by Espressif Systems` 开发板包。
2. 用 Arduino IDE 依次打开 `firmware/` 下的 4 个工程并逐一验证：
   - **`01_blink_test`**：确认数据线、端口与 `USB CDC On Boot: Enabled` 设置正常。
   - **`02_sensor_calibration`**：记录传感器在**空气中（最干）**和**水中（最湿）**的数值。
   - **`03_mosfet_pump_test`**：把水泵放入水杯中，确认 MOSFET 能正常启停水泵。
   - **`04_auto_watering`**：将第 2 步测得的干/湿校准值填入代码顶部常量，烧录运行。
