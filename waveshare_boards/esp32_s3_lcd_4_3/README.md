# ESP32-S3-LCD-4.3

Select `esp32_s3_lcd_4_3` with ESP Board Manager. This definition targets
the non-touch ESP32-S3-LCD-4.3 (SKU 30493), not the 4.3B or 4.3C boards.
It configures the RGB565 display, shared I2C bus and CH422G display controls.
For touch input, select the [GT911 profile](../esp32_s3_touch_lcd_4_3/README.md).
The tested touch board also carries the `ESP32-S3-LCD-4.3` rear label.

The CH422G initializes its outputs high before board defaults are applied.
EXIO5 is then set low to select USB. Applications using CAN must explicitly
select CAN instead. The SD, RS485 and CAN peripherals are not configured.

The display panel handle must be reset and initialized by the application
before use. This board requires ESP-IDF 5.4 or later and octal PSRAM.

## BOOT button

The [schematic](https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-4.3/ESP32-S3-Touch-LCD-4.3-Sch.pdf)
shows BOOT on GPIO0. The [LCD pin table](https://docs.waveshare.com/ESP32-S3-Touch-LCD-4.3)
assigns the same pin to G3 (green data bit 3). This board definition keeps
GPIO0 assigned to the RGB panel, so devtool receives no BOOT button events.
Use BOOT for download mode at reset. Testing it as a GPIO input requires
leaving the RGB panel uninitialized.

## Flash size

On 29 Dec 2026, devtool booted with ESP-IDF 6.1 after changing the image
flash size from 16 MB to **8 MB**. See [BOOT button](#boot-button) for the GPIO0 limitation.
The [board defaults](sdkconfig.defaults.board)
set `CONFIG_ESPTOOLPY_FLASHSIZE_8MB=y`.

If startup reports that the detected flash is smaller than the image header,
check the active `sdkconfig`. An existing configuration can retain the old
setting. Select 8 MB under **Serial flasher config** in `idf.py menuconfig`,
check that any custom partition table fits in 8 MB, then rebuild and flash.

## Related hardware

- [Elektroda’s 4.3-inch touch board bring-up](https://www.elektroda.com/news/news4123869.html)
  describes a similar 8 MB versus 16 MB mismatch in PlatformIO and explains
  how the partition layout affected startup.
- [Waveshare’s ESP32-S3-Touch-LCD-4.3B-new wiki](https://www.waveshare.net/wiki/ESP32-S3-Touch-LCD-4.3B-new)
  lists 8 MB flash and 8 MB PSRAM for the 4.3B-new touch model. Use this
  for memory comparison only. Its pinout and panel settings are outside
  the scope of this board definition.
