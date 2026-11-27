/*
 * 第 2 步：电容式土壤湿度传感器校准程序
 *
 * 接线：
 *   传感器 VCC  -> ESP32-C3 3V3
 *   传感器 GND  -> ESP32-C3 GND
 *   传感器 AOUT -> ESP32-C3 GPIO4
 *
 * 校准方法：
 *   1. 上传程序后打开串口监视器（波特率 115200）。
 *   2. 将传感器擦干悬空放在空气中，等读数稳定后记下数值 -> 作为 DRY_VALUE（干燥值，通常偏大）。
 *   3. 将传感器探针部分（注意不要淹没上方电子元件！）插入清水中，等读数稳定后记下数值 -> 作为 WET_VALUE（湿润值，通常偏小）。
 *   4. 把这两个数值填到 04_auto_watering.ino 顶部的 DRY_VALUE 和 WET_VALUE 中。
 */

const int SENSOR_PIN = 4; // GPIO4 (ADC1_CH4)

int readAverageRaw(int samples = 10) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(SENSOR_PIN);
    delay(20);
  }
  return (int)(sum / samples);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // 12 位精度：0 ~ 4095
  delay(1000);
  Serial.println("=== 土壤湿度传感器校准程序已启动 ===");
  Serial.println("请分别记录：1) 空气中干燥读数  2) 探针浸水湿润读数");
}

void loop() {
  int rawValue = readAverageRaw(10);
  int milliVolts = analogReadMilliVolts(SENSOR_PIN);

  Serial.print("原始 ADC 读数 (0~4095): ");
  Serial.print(rawValue);
  Serial.print("  |  电压: ");
  Serial.print(milliVolts);
  Serial.println(" mV");

  delay(1000);
}
