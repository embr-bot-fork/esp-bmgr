# Waveshare boards

- [ESP32-S3-LCD-4.3](esp32_s3_lcd_4_3/README.md) — non-touch, SKU 30493. See the board notes for display setup and 8 MB flash configuration.
- [ESP32-S3-Touch-LCD-4.3](esp32_s3_touch_lcd_4_3/README.md) — GT911 touch profile, SKU 25948.

## Shared 4.3-inch configuration

Edit the RGB panel, CH422G and I²C bus in [the display-only profile](esp32_s3_lcd_4_3/).
The [touch amendment](amendments/esp32_s3_touch_lcd_4_3/board_amend.yaml)
loads those definitions by name. The touch profile lists the shared devices
in initialization order and adds the GT911.

Keep the board pack together and leave Board Manager auto-amend enabled.
Selecting `esp32_s3_touch_lcd_4_3` loads the shared YAML and Kconfig files.
If the generator cannot find them, check that the pack is in the board
search path and `ESP_BOARD_MANAGER_DISABLE_AUTO_AMEND` is unset.

## RGB frame buffers

Both profiles default to **two frame buffers**. After updating the board
pack, select your profile again with `idf.py bmgr -b <board>` to regenerate
the board settings. Run `idf.py menuconfig`, search for
`WAVESHARE_RGB_FRAME_BUFFERS`, and choose one or two under **Waveshare 4.3
RGB frame buffers**. Save and rebuild. Omit the old double-buffer amendment.

Each 800 × 480 RGB565 buffer uses 750 KiB of PSRAM. Board Manager defaults
an omitted `num_fbs` to 1, which conflicts with `double_fb` when enabled.
The shared YAML explicitly sets `num_fbs: 0` to let the driver choose one
or two from `flags.double_fb`. The generated `CONFIG_WAVESHARE_NUM_FBS`
reflects the selected count.

Applications should check both `num_fbs` and `flags.double_fb` when deciding
whether to use panel buffers for rendering. Allocating two buffers alone
does not synchronize LVGL with panel refresh.
