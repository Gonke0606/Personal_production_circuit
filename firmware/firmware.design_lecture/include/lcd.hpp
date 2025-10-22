#pragma once
#include <cstdint>
#include <stm32f4xx.h>
#include <vector>
#include "const.hpp"

class LCD
{
private:
    std::vector<uint8_t> buf_cmd;
    std::vector<uint8_t> buf_data;
    I2C_HandleTypeDef* i2c_handle;
public:
    LCD() = default;
    void init(I2C_HandleTypeDef* i2c);
    void update();
    void writeCmd(uint8_t cmd);
    void writeData(uint8_t data);
    void clear();
    void setCursor(uint8_t row, uint8_t col);
    void print(char* str);
};

extern LCD lcd;