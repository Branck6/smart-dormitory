# OLED 温湿度显示模块接线记录

## 一、硬件信息

- 主控板：ESP8266
- 显示屏：0.96 英寸 OLED
- 分辨率：128×64
- 通信方式：I2C
- 驱动芯片：SSD1306
- I2C 地址：0x3C
- 温湿度传感器：DHT11

## 二、OLED 接线方式

| OLED 引脚 | ESP8266 引脚 | GPIO |
|---|---|---|
| GND | GND | - |
| VCC | 3V3 | - |
| SCL | D1 | GPIO5 |
| SDA | D7 | GPIO13 |

## 三、其他硬件引脚

| 硬件模块 | ESP8266 引脚 | GPIO |
|---|---|---|
| DHT11 数据线 | D2 | GPIO4 |
| LED 控制 | D5 | GPIO14 |
| 风扇驱动控制 | D6 | GPIO12 |

## 四、开发环境与依赖库

Arduino IDE 所需库：

1. DHT sensor library
2. Adafruit GFX Library
3. Adafruit SSD1306

## 五、实现功能

1. OLED 显示温度数据。
2. OLED 显示湿度数据。
3. OLED 显示风扇开关状态。
4. OLED 显示 LED 开关状态。
5. OLED 显示 Wi-Fi 连接状态。
6. ESP8266 继续通过 UDP 向服务器上报温湿度数据。
7. 浏览器网页继续支持温湿度监测及风扇、LED 控制。

## 六、测试结果

- OLED 初始化成功。
- 温度和湿度显示正常。
- 网页温湿度数据显示正常。
- 网页风扇控制正常。
- 网页 LED 控制正常。
- OLED 设备状态与网页控制联动正常。

## 七、正式程序

`esp8266/smart_dormitory_oled.ino`

## 八、注意事项

- OLED 使用 ESP8266 的 3V3 供电。
- OLED 使用 I2C 通信。
- Wi-Fi 密码等敏感配置不得提交到公共代码仓库。
