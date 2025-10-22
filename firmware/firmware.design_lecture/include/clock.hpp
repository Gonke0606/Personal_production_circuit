#pragma once

#include <cstdint>
extern uint32_t systick_count;

void clock_init();

void delay_ms(uint32_t ms);
void delay_us(uint32_t us);
