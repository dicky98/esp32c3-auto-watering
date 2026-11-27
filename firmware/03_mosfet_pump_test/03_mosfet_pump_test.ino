/*
 * 第 3 步：MOSFET 与 5V 微型水泵开关测试
 *
 * 接线：
 *   MOSFET PWM/SIG -> ESP32-C3 GPIO5
 *   MOSFET GND     -> ESP32-C3 GND
 *   MOSFET DC+/DC- -> 5V 电源正负极
 *   水泵红线/黑线  -> MOSFET OUT+/OUT-
 *
 * 安全提醒：
 *   测试前务必将潜水泵完全浸没在装满水的杯子中，严禁无水干转！
 */

const int PUMP_PIN = 5; // GPIO5 控制 MOSFET
const int LED_PIN  = 8; // 板载蓝灯同步指示水泵状态

void setup() {
  // 上电第一时间关闭水泵，防止启动瞬间误抽水
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // 蓝灯熄灭

  Serial.begin(115200);
  delay(1000);
  Serial.println("=== MOSFET + 水泵开关测试启动 ===");
}

void loop() {
  Serial.println(">>> 开启水泵（2 秒）");
  digitalWrite(PUMP_PIN, HIGH);
  digitalWrite(LED_PIN, LOW); // 蓝灯亮表示抽水中
  delay(2000);

  Serial.println("<<< 关闭水泵（等待 8 秒）");
  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LED_PIN, HIGH); // 蓝灯灭
  delay(8000);
}
