#pragma once

#include <cstdint>
#include <stm32f4xx.h>

struct ScopedLock {
    ScopedLock()
    {
        __disable_irq();
    }
    ~ScopedLock()
    {
        __enable_irq();
    }
};
