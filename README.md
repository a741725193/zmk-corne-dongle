# 防抖时间调整

**更新时间：2026/12/18**

防抖默认值为 **6 ms**，可在 **1–20 ms** 范围内调整。**数值越小，按键响应延迟越低，但对键盘轴体的机械性能要求越高**：如果轴体回弹或触点不稳定，过小的防抖值容易出现双击、连击或断触，需要适当调大；如果轴体品质较好，可以尝试 1–3 ms。修改后会掉电保存，并自动同步到左右两半。

### 按键调整（L1 层）

- 按住层 1 切换键 `&mo 1`；
- 在 L1 层，基础层 **Ctrl** 位置（左下字母行最左侧键）为 `Debounce -`，每按一次减 1 ms；
- 基础层 **Win** 位置（左手拇指第一颗键）为 `Debounce +`，每按一次加 1 ms；
- 到达 1 ms 或 20 ms 后不再变化。DYA Studio 键位编辑器的“其他/Misc”分类中也能看到 `Debounce -` 和 `Debounce +`。

### 通过 DYA Studio 调整

1. 刷入包含本功能的固件并连接键盘（USB 或蓝牙）。
2. 打开 DYA Studio，进入左侧 **Settings** 页面。
3. 在 Power Management 下方点击展开 **Advanced Settings**。
4. 点击 `debounce` 分组展开，修改 `ms` 的数值（1–20）；输入后先写入运行内存。
5. 点击 `debounce` 分组右上角的 **Save** 保存到键盘 flash；**Discard** 撤销未保存修改，**Reset** 恢复默认 6 ms。
6. 如果列表为空，点击 Advanced Settings 右上角的 **Reload**；如果仍看不到 `debounce`，请确认已刷入最新固件（固件需注册 `debounce` 自定义子系统）。

> `debounce` 分组中可以切换 Central / Peripheral 来源；修改 Central 或使用按键会自动同步到另一侧，单独修改 Peripheral 只影响副手半边。

---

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
