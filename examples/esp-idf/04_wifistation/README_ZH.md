# 通过 ESP32-C6 连接 Wi-Fi

[English](README.md) | [简体中文](README_ZH.md)

## 功能

由板载 ESP32-C6 协助 ESP32-P4 连接无线接入点。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 2.4 GHz 无线接入点

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录执行以下命令。确认芯片为 rev1.x 时将 `rev3_x` 改为 `rev1_3`，rev3.x 保持默认。

```bash
profile=rev3_x
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.$profile" menuconfig build flash monitor
```

在 **Example Configuration** 中填写网络名称和密码后保存。

## 预期现象

串口显示分配的 IP 地址，重试耗尽后会报告连接失败。

## 常见问题

日志会输出网络凭据，分享前请脱敏。更新固件前请核对[主机和 C6 的兼容性](../../../docs/P4_C6_HOSTED_WIFI_ZH.md)。
