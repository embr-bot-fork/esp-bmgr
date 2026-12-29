# Waveshare ESP32-S3-Touch-LCD-4.3

Profile for the [original 4.3-inch touch model](https://docs.waveshare.com/ESP32-S3-Touch-LCD-4.3)
with GT911, 800×480 RGB display and 8 MB flash. Excludes 4.3B and 4.3C.

On 29 Dec 2026, devtool verified GT911 touch input with ESP-IDF 6.1 on an
8 MB board marked
`ESP32-S3-LCD-4.3` on the back. The rear label alone does not rule out touch.

In `test/devtool`, select the board and rebuild:

```sh
idf.py bmgr -b esp32_s3_touch_lcd_4_3
idf.py build flash monitor
```

Check that `CONFIG_EMBR_LVGL_INIT_TOUCH=y` in sdkconfig. Tap the center and
each corner. Look for `touch: press` with coordinates near (400, 240) at
the center, increasing to the right and down.

The [reference board configuration](https://github.com/esp-arduino-libs/ESP32_Display_Panel/blob/master/src/board/supported/waveshare/BOARD_WAVESHARE_ESP32_S3_TOUCH_LCD_4_3.h)
holds GPIO4 low during reset via CH422G EXIO1. Board Manager probes
7-bit addresses 0x5D and 0x14 on SDA 8 and SCL 9. If neither responds,
check the touch flex connection with power disconnected and verify the
panel variant. Use [the display-only profile](../esp32_s3_lcd_4_3/README.md)
to run without a touch controller.
