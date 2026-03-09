# STM32_IOT - 智能空间管理系统

> 基于 STM32F103 + ESP8266 + OneNET 的智能空间管理项目，支持人员计数、温湿度采集、状态显示、云端数据上报与门禁远程控制。

## 项目简介

本项目面向教室/会议室/自习室等场景，使用 `STM32F103C8` 作为主控，结合光敏 + 对射红外实现人员进出方向判断，并通过 `ESP8266` 接入 OneNET MQTT 云平台，完成数据上报和远程控制。

项目包含两部分：
- 嵌入式固件（Keil 工程）：负责采集、控制、显示、联网。
- 移动端应用（`Mobile_apps/`，uni-app）：用于查看设备属性并下发门禁控制命令。

## 成果展示
系统实物图:

| 初始化启动 | 进出人员统计 |
|:---:|:---:|
| ![boot-up](docs/boot-up.gif) | ![count](docs/count.gif) |
| 按键呼叫 | 状态灯 |
| ![call](docs/call.gif) | ![status](docs/status.gif) |

## 功能特性

- 人员进出计数：基于 `PB13`（光敏）与 `PB14`（对射红外）触发先后顺序判断进/出。
- 环境监测：`DHT11` 采集温度、湿度。
- 本地显示：`OLED` 实时显示空间状态、温湿度、人数。
- 状态指示：三色 LED 指示状态。
  - 绿色：空闲（`sum == 0`）
  - 蓝色：使用中（`sum > 0`）
  - 红色：清理中（`sum < 0`）
- 服务呼叫：按键中断触发蜂鸣器报警和 OLED 动画。
- 云端通信：通过 MQTT 接入 OneNET，周期上报属性。
- 远程门禁：云端下发 `servo` 属性时触发舵机开/关门。

## 系统架构

```text
Sensors/Key/LED/Buzzer/OLED/Servo
              |
              v
        STM32F103C8 (Firmware)
              |
         USART2 + AT
              |
           ESP8266
              |
             MQTT
              |
            OneNET
              |
      Mobile App (uni-app)
```

## 硬件与引脚映射

| STM32 引脚 | 模块 | 说明 |
| --- | --- | --- |
| `PA0` | DHT11 | 单总线数据 |
| `PA1` | Servo | `TIM2_CH2` PWM 输出 |
| `PA2` | ESP8266 RX | `USART2_TX` |
| `PA3` | ESP8266 TX | `USART2_RX` |
| `PA6` | Key | 外部中断 `EXTI_Line6`，下降沿 |
| `PA9` | 调试串口 TX | `USART1_TX` |
| `PA10` | 调试串口 RX | `USART1_RX` |
| `PB0` | OLED SDA | 软件 I2C |
| `PB1` | OLED SCL | 软件 I2C |
| `PB12` | Buzzer | 低电平触发 |
| `PB13` | LightSensor | `EXTI_Line13`，上升沿 |
| `PB14` | InfraredSensor | `EXTI_Line14`，下降沿 |
| `PC13` | 红灯 | 清理中 |
| `PC14` | 蓝灯 | 使用中 |
| `PC15` | 绿灯 | 空闲 |

## 目录结构

```text
STM32_IOT/
├─ core/                     # CMSIS 与启动/中断相关文件
├─ fwlib/                    # STM32 标准外设库
├─ user/                     # 应用层（main、串口、延时、PWM）
├─ hardware/                 # 硬件驱动层（LED、蜂鸣器、DHT11、OLED、传感器、舵机）
├─ NET/
│  ├─ device/                # ESP8266 AT 驱动（inc/src）
│  ├─ MQTT/                  # MQTT 协议封装
│  ├─ onenet/                # OneNET 接入与数据处理（inc/src）
│  └─ CJSON/                 # JSON 解析库
├─ Mobile_apps/              # uni-app 移动端
├─ docs/                     # 文档与成果图（预留）
├─ output/                   # Keil 编译产物
└─ stm32f103.uvprojx         # Keil 工程文件
```

## 软件环境

- IDE: `Keil MDK-ARM v5`（工程为 ARMCC5 配置）
- 芯片: `STM32F103C8`
- 下载器: `ST-Link` / `J-Link`
- 云平台: `OneNET`（MQTT）
- 网络模块: `ESP8266-01S`（AT 固件）

## 快速开始

### 1. 克隆项目

```bash
git clone <your-repo-url>
```

### 2. 配置云端参数

请根据你的 OneNET 产品信息修改以下文件中的参数：

- `NET/onenet/src/onenet.c`
  - `PROID`
  - `ACCESS_KEY`
  - `DEVICE_NAME`
- `NET/device/src/esp8266.c`
  - `ESP8266_WIFI_INFO`（Wi-Fi SSID/Password）

### 3. 编译与烧录

1. 打开 `stm32f103.uvprojx`
2. 选择目标 `STM32F103`
3. Build（确保无报错）
4. 使用 ST-Link/J-Link Download 到开发板

### 4. 运行验证

- 串口1（`PA9/PA10`）查看调试输出，波特率 `115200`。
- OLED 应显示状态、温湿度、人数。
- 触发进出传感器可观察 `sum` 变化和 LED 状态切换。
- OneNET 平台应收到 `temp/humidity/sum` 属性上报。

## OneNET 数据点与控制

当前固件上报属性（见 `OneNet_FillBuf`）：
- `temp`
- `humidity`
- `sum`

当前固件订阅主题：
- `$sys/{product_id}/{device_name}/thing/property/set`

控制逻辑（见 `OneNet_RevPro`）：
- 收到 `params.servo` 时，执行 `Servo_Toggle()`。

## 移动端说明（Mobile_apps）

`Mobile_apps/` 为 uni-app 工程，`pages/index/index.vue` 已实现：
- 设备属性查询（温度/湿度/人数/门禁状态）
- 门禁开关下发（`servo` 属性）

使用前请根据你的账号与设备信息检查并替换：
- `Mobile_apps/key.js` 中 token 生成参数
- `pages/index/index.vue` 中 `product_id`、`device_name`、接口请求参数

## 注意事项

- `ESP8266` 供电建议独立稳压，避免电流不足导致掉线。
- `DHT11` 数据线建议外接上拉电阻（常见 `4.7k`）。
- 舵机建议独立供电并与主控共地。
- 本仓库中存在明文示例密钥/网络信息，实际部署请更换并避免提交到公开仓库。