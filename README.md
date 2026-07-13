# DHT22 + LCD I2C — AVR Project

Đo nhiệt độ, độ ẩm bằng cảm biến DHT22 và hiển thị lên LCD 16x2 qua module I2C (PCF8574), sử dụng vi điều khiển AVR (ATmega8/16).

## Tính năng

- Đọc nhiệt độ và độ ẩm từ cảm biến DHT22 (giao thức 1-wire tự triển khai).
- Hiển thị kết quả lên LCD 16x2 giao tiếp qua I2C (module PCF8574), độ phân giải 0.1°C / 0.1%.
- Kiểm tra checksum dữ liệu từ cảm biến, hiển thị thông báo lỗi nếu đọc thất bại.
- Driver I2C (TWI) và UART tự viết, không dùng thư viện ngoài.

## Cấu trúc file

| File | Chức năng |
|---|---|
| `set_up.h` | Cấu hình hằng số toàn cục (F_CPU, baudrate, địa chỉ I2C của LCD) |
| `TWI.c` / `TWI.h` | Driver giao tiếp I2C (TWI) mức thấp |
| `LCD_I2C.c` / `LCD_I2C.h` | Driver điều khiển LCD 16x2 qua I2C, chế độ 4-bit |
| `dht22.c` / `dht22.h` | Driver đọc dữ liệu cảm biến DHT22 |
| `UART.c` / `UART.h` | Driver giao tiếp UART (debug) |
| `main.c` | Chương trình chính, vòng lặp đọc cảm biến và hiển thị LCD |

## Sơ đồ kết nối phần cứng

- DHT22: chân data nối vào **PD6**
- LCD I2C module (PCF8574): nối SDA/SCL vào chân TWI của vi điều khiển, địa chỉ mặc định `0x4E` (7-bit `0x27`)

## Build

Sử dụng `avr-gcc` và `avrdude` để biên dịch và nạp chương trình, ví dụ:

```bash
avr-gcc -mmcu=atmega16 -DF_CPU=8000000UL -Os -o main.elf main.c TWI.c LCD_I2C.c dht22.c UART.c
avr-objcopy -O ihex main.elf main.hex
avrdude -c usbasp -p atmega16 -U flash:w:main.hex
```
