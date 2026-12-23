# ES8311 音乐与回声

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I²S 播放内嵌的 `canon.pcm`，也可在 menuconfig 的 **Example Configuration** 下选择回声模式。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 连接到扬声器接口的配套喇叭

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录执行以下命令。确认芯片为 rev1.x 时将 `rev3_x` 改为 `rev1_3`，rev3.x 保持默认。

```bash
profile=rev3_x
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## 预期现象

音乐模式循环播放片段并输出写入字节数，回声模式回放采集的声音。

## 常见问题

喇叭无声时请检查编解码器初始化日志和模式选择。
