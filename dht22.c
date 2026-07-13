#include "dht22.h"
#include "set_up.h"
// ================= CẤU HÌNH CHÂN DHT22 =================
#define DHT_DDR     DDRD
#define DHT_PORT    PORTD
#define DHT_PINR    PIND
#define DHT_PIN     PD6

// =======================================================

static void DHT_Start(void);
static uint8_t DHT_Check_Response(void);
static uint8_t DHT_Read_Byte(void);

// =======================================================

void DHT22_Init(void)
{
    DHT_DDR &= ~(1 << DHT_PIN);
    DHT_PORT |= (1 << DHT_PIN);
}

// =======================================================

static void DHT_Start(void)
{
    DHT_DDR |= (1 << DHT_PIN);

    DHT_PORT &= ~(1 << DHT_PIN);
    _delay_ms(2);

    DHT_PORT |= (1 << DHT_PIN);
    _delay_us(30);

    DHT_DDR &= ~(1 << DHT_PIN);
}

// =======================================================

static uint8_t DHT_Check_Response(void)
{
    uint16_t timeout = 0;

    while ((DHT_PINR & (1 << DHT_PIN)))
    {
        if (++timeout > 200)
            return 0;
        _delay_us(1);
    }

    timeout = 0;
    while (!(DHT_PINR & (1 << DHT_PIN)))
    {
        if (++timeout > 200)
            return 0;
        _delay_us(1);
    }

    timeout = 0;
    while ((DHT_PINR & (1 << DHT_PIN)))
    {
        if (++timeout > 200)
            return 0;
        _delay_us(1);
    }

    return 1;
}

// =======================================================

static uint8_t DHT_Read_Byte(void)
{
    uint8_t i;
    uint8_t data = 0;

    for (i = 0; i < 8; i++)
    {
        while (!(DHT_PINR & (1 << DHT_PIN)));

        _delay_us(40);

        if (DHT_PINR & (1 << DHT_PIN))
        {
            data |= (1 << (7 - i));

            while (DHT_PINR & (1 << DHT_PIN));
        }
    }

    return data;
}

// =======================================================

uint8_t DHT22_Read_Data(uint8_t *humidity_int,
                        uint8_t *humidity_dec,
                        uint8_t *temp_int,
                        uint8_t *temp_dec)
{
    uint8_t RH_H;
    uint8_t RH_L;
    uint8_t T_H;
    uint8_t T_L;
    uint8_t checksum;

    uint16_t humidity;
    uint16_t temperature;

    DHT_Start();

    if (!DHT_Check_Response())
        return 0;

    RH_H     = DHT_Read_Byte();
    RH_L     = DHT_Read_Byte();
    T_H      = DHT_Read_Byte();
    T_L      = DHT_Read_Byte();
    checksum = DHT_Read_Byte();

    if (((RH_H + RH_L + T_H + T_L) & 0xFF) != checksum)
        return 0;

    humidity = ((uint16_t)RH_H << 8) | RH_L;
    temperature = ((uint16_t)T_H << 8) | T_L;

    *humidity_int = humidity / 10;
    *humidity_dec = humidity % 10;

    if (temperature & 0x8000)
    {
        temperature &= 0x7FFF;
    }

    *temp_int = temperature / 10;
    *temp_dec = temperature % 10;

    return 1;
}