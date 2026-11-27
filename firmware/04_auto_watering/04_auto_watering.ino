/*
 * 第 4 步：ESP32-C3 自动浇水完整程序（含防淹死保护）
 *
 * 接线：
 *   土壤湿度传感器 -> VCC: 3V3, GND: GND, AOUT: GPIO4
 *   MOSFET 控制端  -> PWM/SIG: GPIO5, GND: GND
 *   MOSFET 电源/输出 -> 接 5V 供电与 5V 微型潜水泵
 *
 * 使用前请务必先运行 02_sensor_calibration，将实测的干燥/湿润值填到下方！
 */

// ==================== 引脚定义 ====================
const int SENSOR_PIN = 4; // 土壤湿度传感器模拟输出 (ADC1)
const int PUMP_PIN   = 5; // MOSFET 控制信号引脚
const int LED_PIN    = 8; // 板载蓝灯（浇水时点亮）

// ==================== 校准与浇水参数（按实际情况修改） ====================
const int DRY_VALUE = 3000; // 空气中完全干燥时的实测 ADC 值（请替换）
const int WET_VALUE = 1300; // 探针浸入水中时的实测 ADC 值（请替换）

const int WATER_THRESHOLD_PERCENT = 30;            // 土壤湿度低于 30% 时触发浇水
const unsigned long WATER_DURATION_MS = 3000;      // 单次最多浇水 3 秒（防溢出）
const unsigned long COOLDOWN_MS = 10UL * 60 * 1000; // 浇水后冷却 10 分钟（等待水分渗透）
const unsigned long CHECK_INTERVAL_MS = 5000;      // 每 5 秒检测一次湿度

// 传感器断线保护阈值（读数极端异常时禁止启动水泵）
const int SENSOR_MIN_VALID = 100;
const int SENSOR_MAX_VALID = 4050;

unsigned long lastWaterTime = 0;
bool hasWateredOnce = false;

int readMoistureRaw(int samples = 10) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(SENSOR_PIN);
    delay(20);
  }
  return (int)(sum / samples);
}

int rawToPercent(int raw) {
  // 电容式传感器通常是“越干数值越大，越湿数值越小”
  int percent = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  return constrain(percent, 0, 100);
}

void runWateringCycle() {
  Serial.print(">>> 土壤偏干，开始浇水 ");
  Serial.print(WATER_DURATION_MS / 1000.0);
  Serial.println(" 秒...");

  digitalWrite(PUMP_PIN, HIGH);
  digitalWrite(LED_PIN, LOW); // 点亮蓝灯
  delay(WATER_DURATION_MS);

  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LED_PIN, HIGH); // 熄灭蓝灯

  lastWaterTime = millis();
  hasWateredOnce = true;
  Serial.println("<<< 浇水完成，进入冷却期等待水分渗透。");
}

void setup() {
  // 开机第一时间确保水泵关闭
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  Serial.begin(115200);
  analogReadResolution(12);
  delay(1000);

  Serial.println("=== ESP32-C3 自动浇水系统已启动 ===");
}

void loop() {
  int raw = readMoistureRaw(10);

  // 安全保护 1：检测传感器是否脱落或接线异常
  if (raw < SENSOR_MIN_VALID || raw > SENSOR_MAX_VALID) {
    Serial.print("[警告] 传感器读数异常 (raw=");
    Serial.print(raw);
    Serial.println(")，请检查接线！已禁止启动水泵。");
    delay(CHECK_INTERVAL_MS);
    return;
  }

  int moisturePercent = rawToPercent(raw);
  Serial.print("ADC=");
  Serial.print(raw);
  Serial.print(" | 当前土壤湿度: ");
  Serial.print(moisturePercent);
  Serial.println("%");

  // 判断是否处于冷却期（安全保护 2：防止水分还没渗透就连续反复浇水）
  bool inCooldown = hasWateredOnce && (millis() - lastWaterTime < COOLDOWN_MS);

  if (moisturePercent < WATER_THRESHOLD_PERCENT) {
    if (inCooldown) {
      unsigned long remainSec = (COOLDOWN_MS - (millis() - lastWaterTime)) / 1000;
      Serial.print("湿度偏低，但仍在冷却期，剩余约 ");
      Serial.print(remainSec);
      Serial.println(" 秒");
    } else {
      runWateringCycle();
    }
  }

  delay(CHECK_INTERVAL_MS);
}
