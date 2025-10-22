#include "sensor.hpp"

CurrentSensor sensor;

void CurrentSensor::init(DFSDM_Filter_HandleTypeDef *handle) {
    dfsdm_handle = handle;
    dma_half_flag = false;
    dma_full_flag = false;
    HAL_DFSDM_FilterRegularStart_DMA(dfsdm_handle, dma_buffer, DMA_BUFFER_SIZE);
}

void CurrentSensor::update() {
    // DMAの前半
    if (dma_half_flag) {
        dma_half_flag = false;
        processDmaBuffer(&dma_buffer[0], SAMPLE_SIZE);
    }
    // DMAの後半
    if (dma_full_flag) {
        dma_full_flag = false;
        processDmaBuffer(&dma_buffer[SAMPLE_SIZE], SAMPLE_SIZE);
    }
}

void CurrentSensor::processDmaBuffer(int32_t* buffer, int32_t len) {
    int64_t sum = 0;
    for (int32_t i = 0; i < len; i++) {
        sum += buffer[i];
    }
    float average = static_cast<float>(sum) / len; // 移動平均フィルタ
    float current_mV = average * (SENSOR_MAX_CURRENT_MA / DFSDM_MAX_VAL); // 電圧換算
    current_mA = current_mV / SHUNT_RESISTANCE_MOHM; // オームの法則
}

float CurrentSensor::getCurrent() {
    return current_mA;
}
void CurrentSensor::dmaHalfCallback() {
    dma_half_flag = true;
}
void CurrentSensor::dmaFullCallback() {
    dma_full_flag = true;
}

extern "C" {
extern DFSDM_Filter_HandleTypeDef hdfsdm2_filter0;

void DFSDM2_FLT0_IRQHandler(void) {
    HAL_DFSDM_IRQHandler(&hdfsdm2_filter0);
}

void HAL_DFSDM_FilterRegConvHalfCpltCallback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter) {
    if(hdfsdm_filter == &hdfsdm2_filter0) {
        sensor.dmaHalfCallback();
    }
}

void HAL_DFSDM_FilterRegConvCpltCallback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter) {
    if(hdfsdm_filter == &hdfsdm2_filter0) {
        sensor.dmaFullCallback();
    }
}
}