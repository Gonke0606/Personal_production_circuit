#pragma once
#include "main.h"
#include "sensor.hpp"
#include "stm32f4xx.h"

class LED
{
public:
    enum class Pattern {
        OFF,
        ON,
        BLINK_SLOW,
        BLINK,
        BLINK_FAST,
        SINGLE_FLASH,
        DOUBLE_FLASH,
    };

    LED(GPIO_TypeDef* port, uint16_t pin)
        : port_(port), pin_(pin)
    {
    }
    void setPattern(Pattern pat);
    void update();


private:
    GPIO_TypeDef* port_;
    uint16_t pin_;
    uint16_t count_ = 0;
    Pattern pat_ = Pattern::OFF;
};

class Switch
{
private:
    GPIO_TypeDef* port_;
    uint16_t pin_;
    bool state_ = false;
    uint16_t count_ = 0;

public:
    Switch(GPIO_TypeDef* port, uint16_t pin)
        : port_(port), pin_(pin)
    {
    }
    bool isOn() const { return state_; }
    void update();
};

class Mode
{
public:
    enum class DebugMode {
        NONE,
        CAN,
        SENSOR,
    };

private:
    /*LED led_update{LED_B_GPIO_Port, LED_B_Pin};*/
    /*LED led_can{LED_Y_GPIO_Port, LED_Y_Pin};*/
    /*LED led_err{LED_R_GPIO_Port, LED_R_Pin};*/
    /*LED led_sensor{LED_G_GPIO_Port, LED_G_Pin};*/
    /*Switch sw1{MODE1_GPIO_Port, MODE1_Pin};*/
    /*Switch sw2{MODE2_GPIO_Port, MODE2_Pin};*/

    DebugMode debug_mode_ = DebugMode::NONE;

public:
    void init();
    void update();
    void setDebugMode(DebugMode mode) { debug_mode_ = mode; }
    void debugUpdate();
};

extern Mode mode;
