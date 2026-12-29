# Waveshare boards

- [ESP32-S3-LCD-4.3](esp32_s3_lcd_4_3/README.md) — non-touch, SKU 30493. See the board notes for display setup and 8 MB flash configuration.
- [ESP32-S3-Touch-LCD-4.3](esp32_s3_touch_lcd_4_3/README.md) — GT911 touch profile, SKU 25948.

## Shared 4.3-inch configuration

Edit the RGB panel, CH422G and I²C bus in [the display-only profile](esp32_s3_lcd_4_3/).
The [touch amendment](amendments/esp32_s3_touch_lcd_4_3/board_amend.yaml)
loads those definitions by name. The touch profile lists the shared devices
in initialization order and adds the GT911.

Keep the board pack together and leave Board Manager auto-amend enabled.
Selecting `esp32_s3_touch_lcd_4_3` automatically applies both YAML fragments.
If the generator cannot find them, check that the pack is in the board
search path and `ESP_BOARD_MANAGER_DISABLE_AUTO_AMEND` is unset.

## RGB frame buffers

Both 4.3-inch profiles default to one frame buffer. To select two, run
the command for your board from `test/devtool` and rebuild.

**Display only**

```sh
idf.py bmgr -b esp32_s3_lcd_4_3 -a ../../waveshare_boards/amendments/double_buffer
idf.py build
```

**GT911 touch**

```sh
idf.py bmgr -b esp32_s3_touch_lcd_4_3 -a ../../waveshare_boards/amendments/double_buffer
idf.py build
```

The [amendment](amendments/double_buffer/display.yaml) sets `num_fbs` to 2.
Each 800 × 480 RGB565 panel buffer uses 750 KiB of PSRAM. With two buffers,
devtool enables LVGL's RGB tearing prevention and direct mode. To return to
one buffer, repeat the board selection without `-a` and its path, then rebuild.
