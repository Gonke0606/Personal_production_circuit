#include "mode.hpp"
#include "can.hpp"
#include "communication.hpp"
#include "sensor.hpp"

Mode mode;

namespace Com = Communication;

void LED::setPattern(Pattern pat)
{
    pat_ = pat;
}

void LED::update()
{
    switch (pat_) {
    case Pattern::OFF:
        HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        break;
    case Pattern::ON:
        HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        break;
    case Pattern::BLINK_SLOW:
        if (count_ < 500) {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }
        count_ = (count_ + 1) % 1000;
        break;
    case Pattern::BLINK:
        if (count_ < 100) {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }
        count_ = (count_ + 1) % 200;
        break;
    case Pattern::BLINK_FAST:
        if (count_ < 50) {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }
        count_ = (count_ + 1) % 100;
        break;
    case Pattern::SINGLE_FLASH:
        if (count_ < 100) {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }
        count_ = (count_ + 1) % 1000;
        break;
    case Pattern::DOUBLE_FLASH:
        if (count_ < 100 || (count_ >= 200 && count_ < 300)) {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }
        count_ = (count_ + 1) % 1000;
        break;
    default:
        break;
    }
}

void Switch::update()
{
    bool current_state = (HAL_GPIO_ReadPin(port_, pin_) == GPIO_PIN_SET);
    if (current_state != state_) {
        count_++;
        if (count_ >= 5) {  // 5ms debounce
            state_ = current_state;
            count_ = 0;
        }
    } else {
        count_ = 0;
    }
}

void Mode::init()
{
    /*led_update.setPattern(LED::Pattern::BLINK);*/
    /*led_can.setPattern(LED::Pattern::SINGLE_FLASH);*/
    /*led_err.setPattern(LED::Pattern::OFF);*/
    /*led_sensor.setPattern(LED::Pattern::OFF);*/
    /**/
    /*led_update.update();*/
    /*led_can.update();*/
    /*led_err.update();*/
    /*led_sensor.update();*/
}

void Mode::debugUpdate()
{
    switch (debug_mode_) {
    case DebugMode::CAN:
        Com::cout << Com::endl;
        break;
    case DebugMode::SENSOR:
        Com::cout << Com::endl;
        break;
    default:
        break;
    }
}

void Mode::update()
{
    /*if (can.state() == CAN::State::STABLE) {*/
    /*    led_can.setPattern(LED::Pattern::BLINK_FAST);*/
    /**/
    /*} else {*/
    /*    led_can.setPattern(LED::Pattern::SINGLE_FLASH);*/
    /*}*/

    /*led_update.update();*/
    /*led_can.update();*/
    /*led_err.update();*/
    /*led_sensor.update();*/
    /*sw1.update();*/
    /*sw2.update();*/
    debugUpdate();
}
