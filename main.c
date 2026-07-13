#include "set_up.h"
#include "LCD_I2C.h"
#include "TWI.h"
#include "UART.h"
#include "dht22.h"

int main(void)
{
    uint8_t hum_int;
    uint8_t hum_dec;
    uint8_t temp_int;
    uint8_t temp_dec;

    char buffer[17];

    LCD_Init();
    DHT22_Init();

    while (1)
    {
        if (DHT22_Read_Data(&hum_int,
                            &hum_dec,
                            &temp_int,
                            &temp_dec))
        {
            LCD_Command(0x80);
            sprintf(buffer, "Temp:%d.%d C",
                    temp_int,
                    temp_dec);
            LCD_String(buffer);

            LCD_Command(0xC0);
            sprintf(buffer, "Hum :%d.%d %% ",
                    hum_int,
                    hum_dec);
            LCD_String(buffer);
        }
        else
        {
            LCD_Command(0x80);
            LCD_String("DHT22 Error    ");

            LCD_Command(0xC0);
            LCD_String("Check Sensor   ");
        }

        _delay_ms(500);
    }
}