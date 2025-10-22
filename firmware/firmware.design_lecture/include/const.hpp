#pragma once
#include <cstdint>
#include <stm32f4xx.h>
#include "stm32f413xx.h"

// 電流センサ関連定数
const int16_t SAMPLE_SIZE = 32; // デシメーション比
const int16_t DMA_BUFFER_SIZE = SAMPLE_SIZE * 2; // ダブルバッファリング
const int16_t SHUNT_RESISTANCE_MOHM = 1.0f; // シャント抵抗の抵抗値[mΩ] 要変更
const int64_t DFSDM_MAX_VAL = 8388607.0f; //DFSDMの最大値
const int16_t SENSOR_MAX_CURRENT_MA = 3000.0f; //センサの最大電流値[mA] 要変更
const int16_t CURRENT_SENSOR_ID = 0x001; // 電流センサのCAN ID

// LCD関連定数
const int16_t LCD_ADDRESS = 0x7C; // LCDのI2Cスレーブアドレス
const int16_t CMDSEND = 0x00; // コマンド送信
const int16_t DATASEND = 0x80; // データ送信
const int16_t CLEAR_DISPLAY = 0x01; // 画面クリア
const int16_t TURNON_DISPLAY = 0x06; // ディスプレイON、カーソルOFF
const int16_t DIRECT_CURSOR = 0x06; // カーソル移動方向設定
const int16_t SET_DISPLAY = 0x38; // ディスプレイ設定