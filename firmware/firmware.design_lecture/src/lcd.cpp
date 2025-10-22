#include "lcd.hpp"

LCD lcd;

void LCD::init(I2C_HandleTypeDef* i2c) {
    i2c_handle = i2c;
    buf_cmd.push_back(CMDSEND);
    buf_data.push_back(DATASEND);

    writeCmd(CLEAR_DISPLAY);
    HAL_Delay(5);
    writeCmd(SET_DISPLAY);
    HAL_Delay(5);
    writeCmd(TURNON_DISPLAY);
    HAL_Delay(5);
    writeCmd(DIRECT_CURSOR);
    HAL_Delay(5);

    setCursor(0, 0);
}

void LCD::update() {}

// コマンドの送信
void LCD::writeCmd(uint8_t cmd) {
    buf_cmd.push_back(cmd);
    HAL_I2C_Master_Transmit(i2c_handle, LCD_ADDRESS, buf_cmd.data(), buf_cmd.size(), HAL_MAX_DELAY);
    buf_cmd.pop_back();
}

// データの送信
void LCD::writeData(uint8_t data) {
    buf_data.push_back(data);
    HAL_I2C_Master_Transmit(i2c_handle, LCD_ADDRESS, buf_data.data(), buf_data.size(), HAL_MAX_DELAY);
    buf_data.pop_back();
}

// 画面クリア
void LCD::clear() {
    writeCmd(CLEAR_DISPLAY);
    HAL_Delay(5);
}

// カーソル位置設定
void LCD::setCursor(uint8_t col, uint8_t row) {
    uint8_t addr = (row == 0) ? 0x00 : 0x40; // 0だったら0x00, 1だったら0x40
    addr += col;
    writeCmd(DATASEND | addr);
}

// 文字列出力
void LCD::print(char* str) {
    while (*str) {
        writeData((uint8_t)*str++);
    }
}