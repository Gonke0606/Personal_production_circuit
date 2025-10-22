#pragma once

#include "mode.hpp"
/*#include "can.h"*/
#include <cstdint>
#include <stm32f4xx.h>
#include "const.hpp"
#include "clock.hpp"
#include "main.h"
#include "sensor.hpp"
#include "stm32f413xx.h"
#include <cstdio>

class CAN
{
public:
    enum class State {
        UNSTABLE = 0,
        STABLE = 1,
    };

    CAN()
    {
    }
    void init();
    void receive();
    void send(uint32_t can_id);
    void print();
    void update();
    State state() const { return state_; }

private:
    State state_ = State::UNSTABLE;
    static constexpr uint32_t DEVICE_CAN_ID_BASE = 0x250;
    static constexpr uint32_t SELF_CAN_ID = 0x001;
};

extern CAN can;
