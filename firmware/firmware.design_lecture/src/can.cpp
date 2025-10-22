#include "can.hpp"
/*#include "can.h"*/

extern CAN_HandleTypeDef hcan2;

CAN can;

uint8_t data[8] = {0};

void CAN::init()
{
    // フィルタの設定
    CAN_FilterTypeDef canfilterconfig;
    canfilterconfig.FilterIdHigh = 0x001 << 5;
    canfilterconfig.FilterIdLow = 0x002 << 5;
    canfilterconfig.FilterMaskIdHigh = 0x003 << 5;
    canfilterconfig.FilterMaskIdLow = 0x004 << 5;
    canfilterconfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    canfilterconfig.FilterBank = 0;
    canfilterconfig.FilterMode = CAN_FILTERMODE_IDLIST;
    canfilterconfig.FilterScale = CAN_FILTERSCALE_16BIT;
    canfilterconfig.FilterActivation = ENABLE;
    canfilterconfig.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan2, &canfilterconfig);

    // CANの開始と割り込み有効化
    HAL_CAN_Start(&hcan2);
    HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING);
}

// 受信
void CAN::receive() {
    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];
    if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &rxHeader, rxData) == HAL_OK) {
        uint32_t can_id = rxHeader.StdId; // idの取得
        if (can_id == CURRENT_SENSOR_ID) {
            for (uint8_t i=0; i<8; i++) data[i] = rxData[i]; // 1バイトのデータ受信
        }
    }
    
}

// 送信
void CAN::send(uint32_t can_id) {
    CAN_TxHeaderTypeDef txHeader;
    uint32_t txMailbox;

    // 送信用インスタンスを設定する
    txHeader.StdId = can_id;
    txHeader.ExtId = 0;
    txHeader.RTR = CAN_RTR_DATA;
    txHeader.IDE = CAN_ID_STD;
    txHeader.DLC = 8; // データ長を8バイトに設定
    txHeader.TransmitGlobalTime = DISABLE;

    uint8_t txData[8];
    for (uint8_t i=0; i<8; i++) {
        txData[i] = data[i]; // 送信データの設定
    }

    if (HAL_CAN_AddTxMessage(&hcan2, &txHeader, txData, &txMailbox) != HAL_OK) {
        Error_Handler();
    }
}

// データ表示
void CAN::print() {
    printf("CAN Data: ");
    for (int i = 0; i < 8; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

void CAN::update() {
}

extern "C" {
// 割り込みハンドラ
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    if (hcan == &hcan2) {
        can.receive();
    }
}
}