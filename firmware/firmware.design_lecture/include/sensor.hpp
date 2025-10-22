#pragma once
#include <cstdint>
#include "stm32f413xx.h"
#include "main.h"
#include "const.hpp"

class CurrentSensor
{
private:
    float current_mA;
    DFSDM_Filter_HandleTypeDef *dfsdm_handle;
    int32_t* channel;
    int32_t dma_buffer[DMA_BUFFER_SIZE];
    volatile bool dma_half_flag;
    volatile bool dma_full_flag;
public:
    CurrentSensor() {}
    void init(DFSDM_Filter_HandleTypeDef *handle);
    void update();
    void processDmaBuffer(int32_t* buffer, int32_t len);
    float getCurrent();
    void dmaHalfCallback();
    void dmaFullCallback();
};

extern CurrentSensor sensor;
