/*
 * 第 1 步：ESP32-C3-SuperMini 点灯与串口测试
 *
 * 目的：验证 Arduino IDE 配置、Type-C 数据线和开发板通信正常。
 * 注意：在 Arduino IDE 菜单「工具」中，务必将 "USB CDC On Boot" 设为 "Enabled"。
 */

// ESP32-C3-SuperMini 板载蓝色 LED 连接在 GPIO 8（低电平点亮）
const int LED_PIN = 8;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // 初始先熄灭

  Serial.begin(115200);
  delay(1000);
  Serial.println("=== ESP32-C3-SuperMini 启动成功！ ===");
}

void loop() {
  digitalWrite(LED_PIN, LOW); // LOW = 点亮蓝灯
  Serial.println("LED 点亮 - 开发板运行正常");
  delay(1000);

  digitalWrite(LED_PIN, HIGH); // HIGH = 熄灭蓝灯
  Serial.println("LED 熄灭");
  delay(1000);
}
