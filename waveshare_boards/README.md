# Waveshare boards

## ESP32-S3-LCD-4.3

Select `esp32_s3_lcd_4_3` with ESP Board Manager. This definition targets
the non-touch ESP32-S3-LCD-4.3 (SKU 30493), not the 4.3B or 4.3C boards.
It configures the RGB565 display, shared I2C bus and CH422G display controls.
The touch version is not configured.

The CH422G initializes its outputs high before board defaults are applied.
EXIO5 is then set low to select USB; applications using CAN must explicitly
select CAN instead. The SD, RS485 and CAN peripherals are not configured.

The display panel handle must be reset and initialized by the application
before use. This board requires ESP-IDF 5.4 or later and octal PSRAM.
Physical hardware verification is still required.
