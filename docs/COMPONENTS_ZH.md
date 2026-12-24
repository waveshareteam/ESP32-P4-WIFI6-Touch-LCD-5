[English](COMPONENTS.md) · [文档索引](README_ZH.md)

# 组件归属与依赖策略

任何名为 `components` 的目录都必须先按行为和维护归属分类，再决定是否迁移；仅凭目录位置
不能判断组件可以删除。

## 保留的本地内容

| 内容 | 分类 | 保留原因 |
| --- | --- | --- |
| 05_sdmmc 中的 `sd_card` | 示例测试支持 | 执行开发板 SD 引脚、上拉、电压和串扰检查 |
| 08 和 12 中的 `bsp_extra` | 产品板级 glue | 组合开发板音频、文件遍历、播放和录音行为 |
| 10 中的 `esp_extractor` | 预编译媒体适配器 | 包含目标相关静态库与格式注册；替换前必须取得 ABI、源码和许可证证据 |
| `brookesia_app_squareline_demo` | 产品演示功能 | 实现仓库中的 Brookesia 应用，不属于通用板级支持 |
| `brookesia_core` | 嵌入式上游集成 | 使用 release/v0.6 架构并包含仓库兼容性调整 |

两份 `bsp_extra` 可作为后续去重候选，但必须先证明其调用点以及 USB/音频行为等价。

## Board Manager

12 个 ESP-IDF 工程均固定使用 [waveshare/waveshare_boards 0.4.1](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1)。
两款套装共用 [LCD-5 整板定义](https://github.com/waveshareteam/waveshare_boards/tree/v0.4.1/boards/esp32_p4_wifi6_touch_lcd_5)。
-C 款随附 OV5647，仅 09 按需启动摄像头，与显示共享 PHY 电源、与触摸共享 I²C 总线。

HX8394 V1 使用 720 × 1280 RGB565、58 MHz 像素时钟和两条 700 Mbit/s DSI 通道。
已确认使用 V2 屏时，在 menuconfig 中启用 `LCD5_PANEL_V2`，沿用 65 MHz 时序和每通道 800 Mbit/s 速率。屏幕版本与芯片修订版、是否随附摄像头相互独立。
PHY 时钟源保留为零，由 IDF 按芯片修订版选择。板包跳过 HX8394 独立 I²C 初始化，应用在屏幕初始化后开启背光。
GT911 依次探测 0x5D 和 0x14，不分配复位和中断 GPIO。

| 示例 | 应用设置 |
| --- | --- |
| 01、02 | 读取所选板名，不启动无关设备。 |
| 03、04 | I²C 控制台保留可重配的端口 0。联网前核对 ESP-Hosted SDIO 参数与板包是否一致。 |
| 05 | SDMMC 槽 1，20 MHz，内部上拉，16 KiB 分配单元。诊断选项可覆盖默认引脚。 |
| 06 | ES8311 使用 I²S0 双工，16 kHz、16 位立体声，384 倍主时钟，I²C0 开启内部上拉。 |
| 07、12 | 直接访问面板，使用三缓冲。USB 示例同时使用 GT911 HID 和 ES8311、ES7210 音频接口。 |
| 08、09、11 | LVGL 9.5.0、三缓冲和 GT911 输入。 |
| 10 | 双缓冲，SDMMC 槽 0，高速模式，64 KiB 分配单元。扬声器初始化失败时仍可播放视频。 |

## ESP32-P4 revision 默认配置

全部 12 个第一方示例的默认配置面向 ESP32-P4 rev3.x 芯片，使用
`CONFIG_ESP32P4_REV_MIN_300` 符号和 250 MHz PSRAM；USB 扩展屏的 ESP32-P4 overlay
也使用相同默认值。仓库保留显式 `rev1_3` profile 兼容 rev1.x，并使用 200 MHz PSRAM；
CI 会同时构建和发布两个 profile，烧录器在只读芯片探测后选择匹配的 profile。

## Brookesia 依赖约定

仓库中的 Brookesia core 标识为 release/v0.6 集成。ESP-IDF v6.1.1 使用 esp-boost 0.6.0。LVGL 保持固定为 9.5.0，因为仓库的 ESP-IDF 6 兼容调整基于该版本。

旧版 AI framework 被有意隐藏并关闭，因为其依赖栈未包含在本产品集成中。重新启用它必须进行
明确的 Brookesia 架构升级，并通过完整 IDF 矩阵；这不是只改 menuconfig 即可完成的工作。

## MP4 音频编解码器边界

MP4 示例将 `espressif/esp_audio_codec` 精确固定在 2.5.0。2.6.0 及后续版本要求
ESP32-P4 revision 3 或更新芯片，而显式 `rev1_3` profile 仍保留 rev1.x 支持。修改这一
版本约束前，必须取得硬件 revision 证据并通过完整 ESP-IDF 矩阵。

## 审查规则

- 不把嵌入式上游文档或许可证当作产品本地内容翻译修改。
- 用于 Registry 发布的组件 manifest 只能依赖已经发布的 Registry 版本，不能携带临时 Git 或 path 依赖。
- 源代码级初始化选择和成功 CI 只代表编译证据；显示行为必须完成 HIL 验证。
- 在 manifest 附近保留版本范围的原因和重新评估条件。
