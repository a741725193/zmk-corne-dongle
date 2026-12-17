# Debounce Adjustment

**Last updated: 2026/12/18**

The default debounce value is **6 ms** and can be adjusted from **1 to 20 ms**. **A smaller value lowers key response latency, but places higher demands on the mechanical performance of the switches**: noisy or slow switches may chatter, double-type or miss presses at very low values, in which case the debounce time should be increased; with good switches you can try 1–3 ms. The value is persisted across reboots and synced to both halves.

### With keys (layer 1)

- Hold layer 1 with `&mo 1`.
- On layer 1, the default-layer **Ctrl** position (leftmost key of the bottom alpha row) is `Debounce -` (1 ms down per press).
- The default-layer **Win** position (first left thumb key) is `Debounce +` (1 ms up per press).
- Values clamp at 1 ms and 20 ms. `Debounce -` and `Debounce +` also appear under the Misc category in DYA Studio's keymap editor.

### With DYA Studio

1. Flash the firmware with this feature and connect the keyboard over USB or Bluetooth.
2. Open DYA Studio and go to the **Settings** tab.
3. Expand **Advanced Settings** below Power Management.
4. Expand the `debounce` section and edit `ms` (1–20). The value is written to RAM first.
5. Click **Save** in the `debounce` section to persist it to flash; **Discard** reverts unsaved edits and **Reset** restores the default 6 ms.
6. If the list is empty, click **Reload** in Advanced Settings. If `debounce` is still missing, make sure the latest firmware with the registered `debounce` custom subsystem is flashed.

> The `debounce` section has Central / Peripheral sources. Editing Central or using the keys syncs to the other half automatically; editing only Peripheral changes the peripheral half alone.

---

- [Chinese](README.md)
- [English](README_EN.md)

# Update List

- 2026/11/29
  1. Firmware upgraded to **ZMK 4.1** (`cormoran/zmk#main+dya` + Zephyr 4.1); the DYA Studio protocol is updated accordingly.
  2. **Flash all three boards together**: dongle, left half and right half. The 4.1 split protocol is not compatible with the old 0.3 firmware, so a half-flashed keyboard will not connect.
  3. Flash order: flash `settings_reset` once on every board (clears the old pairing), then flash the matching firmware:
     - Dongle: `eyeslash_corne_central_dongle_oled.uf2`
     - Left: `eyeslash_corne_peripheral_left-nice_nano__zmk-zmk.uf2`
     - Right: `eyeslash_corne_peripheral_right-nice_nano__zmk-zmk.uf2`
  4. The nice!view on both halves now uses the built-in ZMK status screen instead of the third-party animated screen (that animation only supported the old ZMK). Layer, battery and connection status are unchanged.
  5. Keys, encoder, RGB effects, backlight and DYA Studio remapping are unchanged.

- 2026/6/22
  1. The keyboard now supports key remapping via DYA STUDIO. Chinese users should contact the seller for the Chinese installer. This PC software offers better key remapping than ZMK Studio.
     Site: https://studio.dya.cormoran.works/

- 2024/12/21
  1. Added support for zmk-studio (only the left half needs reflashing).
- 2024/10/24
  1. Modified power supply mode to reduce power consumption.
  2. Fixed the automatic shut-off feature for RGB power supply.

> If your keyboard was updated before October 24, please update to the latest firmware.
> 
---
# Contact Me

For 3D printed model files or any issues and malfunctions with the keyboard, please contact 380465425@qq.com

# Corne Keymap

<img src="keymap-drawer/corne.svg" >
