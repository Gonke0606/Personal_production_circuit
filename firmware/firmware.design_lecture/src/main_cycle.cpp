#include "main_cycle.hpp"
#include "can.hpp"
#include "clock.hpp"
#include "communication.hpp"
#include "mode.hpp"
#include "sensor.hpp"
#include "lcd.hpp"
#include "const.hpp"
#include "stm32f413xx.h"
#include "tim.h"
#include "utils.hpp"

extern I2C_HandleTypeDef hi2c1;
extern DFSDM_Filter_HandleTypeDef hdfsdm2_filter0;

void main_cycle()
{
    clock_init();
    Communication::Command::init();
    mode.init();
    sensor.init(&hdfsdm2_filter0);
    lcd.init(&hi2c1);
    can.init();

    start_callback();

    while (1) {
        Communication::update();
    }
}

void start_callback()
{
    HAL_TIM_Base_Start_IT(&htim1);
}

void callback_1ms()
{
    can.update();
    mode.update();
    lcd.update();
    sensor.update();
}

extern "C" {

extern TIM_HandleTypeDef htim1;

void TIM1_UP_TIM10_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim1);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    if (htim == &htim1) {
        callback_1ms();
    }
}
}
