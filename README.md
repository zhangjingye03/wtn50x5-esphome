# WTN50X5 ESPHome External Component

ESPHome external component for Waytronic WTN50x5 series voice chips (WTN5055/5025/5085).
This implements the 1-wire and 2-wire serial control described in the WTN5-series datasheet.

Note: This library is vibe-coded by ChatGPT.

## Features
- 1-wire (DATA only) or 2-wire (CLK + DATA) control
- Actions: play, stop, loop, set_volume
- Optional BUSY input pin (not used yet, but reserved)

## Install (local external component)
```yaml
external_components:
  - source:
      type: local
      path: ./wtn50x5/components
    components: [wtn50x5]
```

## Basic Usage
```yaml
wtn50x5:
  id: voice
  data_pin: GPIO2
  # clk_pin omitted => 1-wire mode (PA1/SCL)
  # clk_pin: GPIO4   # uncomment for 2-wire mode (CLK + DATA)
  # busy_pin: GPIO12 # optional, input only

on_boot:
  then:
    - wtn50x5.set_volume:
        id: voice
        level: 10
    - wtn50x5.play:
        id: voice
        address: 0x00
```

## Actions
- `wtn50x5.play` (address: 0..255)
- `wtn50x5.stop`
- `wtn50x5.loop`
- `wtn50x5.set_volume` (level: 0..15)

## Notes
- Voice addresses are 0x00..0xCF (per datasheet).
- Volume commands are 0xE0..0xEF (level 0..15).
- Timing defaults: 5ms wake, 200/600us pulses, 10ms inter-command gap.

## Examples
See `wtn50x5/examples/` for ready-to-use snippets.

---

## 中文说明

这是适用于唯创 WTN50x5 系列语音芯片（WTN5055/WTN5025/WTN5085）的 ESPHome 外部组件，
实现了 WTN5 系列数据手册中的 1 线/2 线串口控制方式。

### 功能
- 支持 1 线（仅 DATA）或 2 线（CLK + DATA）控制
- 支持动作：播放、停止、循环、音量设置
- 预留 BUSY 引脚（暂未使用）

### 安装（本地 external_components）
```yaml
external_components:
  - source:
      type: local
      path: ./wtn50x5/components
    components: [wtn50x5]
```

### 基本用法
```yaml
wtn50x5:
  id: voice
  data_pin: GPIO2
  # 不配置 clk_pin => 1 线模式（PA1/SCL）
  # clk_pin: GPIO4   # 2 线模式（CLK + DATA）
  # busy_pin: GPIO12 # 可选，仅输入

on_boot:
  then:
    - wtn50x5.set_volume:
        id: voice
        level: 10
    - wtn50x5.play:
        id: voice
        address: 0x00
```

### 动作列表
- `wtn50x5.play`（address：0..255）
- `wtn50x5.stop`
- `wtn50x5.loop`
- `wtn50x5.set_volume`（level：0..15）

### 说明
- 语音地址范围：0x00..0xCF（参考数据手册）
- 音量命令范围：0xE0..0xEF（level 0..15）
- 时序默认：唤醒 5ms，脉冲 200/600us，命令间隔 10ms
