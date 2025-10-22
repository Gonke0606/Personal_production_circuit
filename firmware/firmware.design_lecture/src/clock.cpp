#include "clock.hpp"
#include "main.h"
#include "main_cycle.hpp"
#include "stm32f4xx.h"
#include "utils.hpp"

#include "tim.h"
#include <stdio.h>

extern uint32_t SystemCoreClock;
static uint32_t systick_max_value;

void clock_init()
{
    SystemCoreClockUpdate();
    systick_max_value = SystemCoreClock / 1000;  // callbackは1kHz
    HAL_SYSTICK_Config(systick_max_value);
    HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

uint32_t get_systick_value()
{
    return SysTick->VAL;
}

// 新旧のSysTickの値から経過したクロックを数える
// SysTickの値はカウントダウンされていくことに注意
// 1ms以上経過するとオーバーフローする
uint32_t calc_elapsed_clock(uint32_t new_systick, uint32_t old_systick)
{
    if (old_systick >= new_systick) {
        return old_systick - new_systick;
    } else {
        return old_systick + systick_max_value - new_systick;
    }
}

/*!
 * \brief ミリ秒単位のディレイ
 *
 * \param[in] ms ミリ秒単位の待ち時間
 */
void delay_ms(uint32_t ms)
{
    delay_us(1000 * ms);
}

/*!
 * \brief マイクロ秒単位のディレイ
 *
 * \param[in] us マイクロ秒単位の待ち時間
 */
void delay_us(uint32_t us)
{
    uint32_t old_clock = get_systick_value();
    uint64_t delay_clock = us * (SystemCoreClock / 1000000);
    uint64_t lapse_clock = 0;
    while (lapse_clock < delay_clock) {
        uint32_t new_clock = get_systick_value();
        uint32_t diff_clock = calc_elapsed_clock(new_clock, old_clock);
        lapse_clock += diff_clock;
        old_clock = new_clock;
    }
}

static uint32_t ticktimer_start_val;

void ticktimer_start()
{
    ticktimer_start_val = get_systick_value();
}

float ticktimer_stop()
{
    uint32_t ticktimer_end_val = get_systick_value();
    return (float)calc_elapsed_clock(ticktimer_end_val, ticktimer_start_val) / SystemCoreClock;
}

extern "C" {
void SysTick_Handler(void)
{
    HAL_IncTick();
}
}
