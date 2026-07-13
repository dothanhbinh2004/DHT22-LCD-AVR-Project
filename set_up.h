#ifndef SET_UP_H
#define SET_UP_H

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>

// ================= CẤU HÌNH HỆ THỐNG =================
#define BAUD 9600
#define UBRR_VAL ((F_CPU/16/BAUD)-1)
#define SCL_CLOCK 100000L
#define LCD_ADDR 0x4E

#endif