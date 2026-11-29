- [中文](README.md)
- [English](README_EN.md)

# 更新列表

- 2026/11/29
  1. 固件升级到 **ZMK 4.1**（`cormoran/zmk#main+dya` + Zephyr 4.1），DYA Studio 协议同步更新。
  2. **升级必须三块一起刷**：接收器、左手、右手。4.1 的分体协议与旧版 0.3 固件不兼容，只刷一半会连不上。
  3. 刷机顺序：每块板先刷一次 `settings_reset`（清除旧配对），再刷对应固件：
     - 接收器：`eyeslash_corne_central_dongle_oled.uf2`
     - 左手：`eyeslash_corne_peripheral_left-nice_nano__zmk-zmk.uf2`
     - 右手：`eyeslash_corne_peripheral_right-nice_nano__zmk-zmk.uf2`
  4. 左右手 nice!view 由第三方自定义动画屏改为 ZMK 内置状态屏（原动画仅支持旧版 ZMK）。层级、电量、连接状态等功能不变。
  5. 按键、编码器、RGB 灯效、背光、DYA Studio 改键功能保持不变。

- 2026/6/22
  1. 键盘支持 DYA STUDIO 改键。中文用户联系店主索取中文版 DYA STUDIO 安装包，这个上位机软件改键比 ZMK Studio 更好用。
     官网：https://studio.dya.cormoran.works/

- 2024/12/21
  1. 增加 zmk-studio 支持（只需要刷新左手即可使用）。
- 2024/10/24
  1. 修改供电模式，功耗降低。
  2. 修正 RGB 供电自动关闭的功能。

> 建议老用户更新最新的固件。
> 
---
# 联系我

如需 3D 打印的模型文件或者键盘有任何异常和故障，请联系 380465425@qq.com

# Corne 键位图

<img src="keymap-drawer/corne.svg" >
