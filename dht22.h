#ifndef DHT22_H_
#define DHT22_H_

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

void DHT22_Init(void);

uint8_t DHT22_Read_Data(uint8_t *humidity_int,
                        uint8_t *humidity_dec,
                        uint8_t *temp_int,
                        uint8_t *temp_dec);

#endif