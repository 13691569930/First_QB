#include "MCP2515.h"
#include "main.h"
#include "can.h"

#define StdID_Low        0x200
#define StdID_High       0x1FF

uint8_t TxData_Low[8] = {0x00};
uint8_t TxData_High[8] = {0x00};
uint8_t RxData_Low[8] = {0x00};
uint8_t RxData_High[8] = {0x00};

CAN_TxHeaderTypeDef TxHeader;
CAN_RxHeaderTypeDef RxHeader;



void MCP2515_Init()
{
    //初始化CAN信息
    TxHeader.StdId = StdID_Low;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 8;

    RxHeader.StdId = 0x201;
    RxHeader.IDE = CAN_ID_STD;
    RxHeader.RTR = CAN_RTR_DATA;
    RxHeader.DLC = 8;

    HAL_CAN_Start(&hcan2);
    HAL_CAN_ActivateNotification(&hcan2,CAN_IT_RX_FIFO0_MSG_PENDING);
    HAL_CAN_ActivateNotification(&hcan2 , CAN_IT_RX_FIFO1_MSG_PENDING);
}



void TxData_Calculate(uint8_t Channel ,int16_t Current)
{
    if (Channel <=4 && Channel >=1)
    {

        int16_t clippedCurrent = Current;
        if (clippedCurrent > 16384) {
            clippedCurrent = 16384;
        } else if (clippedCurrent < -16384) {
            clippedCurrent = -16384;
        }

        //Calculate Data
        TxData_Low[2*Channel-1] = (uint16_t)clippedCurrent & 0xFF ; //低8位
        TxData_Low[2*Channel-2] = ((uint16_t)clippedCurrent >> 8) & 0xFF ; //高8位


    }

    else if (Channel >=5 && Channel <=8)
    {


        int16_t clippedCurrent = Current;
        if (clippedCurrent > 16384) {
            clippedCurrent = 16384;
        } else if (clippedCurrent < -16384) {
            clippedCurrent = -16384;
        }

        Channel = Channel -4;

        //Calculate Data
        TxData_High[2*Channel-1] = (uint16_t)clippedCurrent & 0xFF ; //低8位
        TxData_High[2*Channel-2] = ((uint16_t)clippedCurrent >> 8) & 0xFF ; //高8位
    }
}

void MCP2515_Drive(uint8_t Channel ,int16_t Current)
{
    TxData_Calculate(Channel,Current);

    if (Channel <=4 && Channel >=1)
    {
        TxHeader.StdId = StdID_Low;
        HAL_CAN_AddTxMessage(&hcan2,&TxHeader,TxData_Low,NULL);
    }
    else if (Channel >=5 && Channel <=8)
    {
        TxHeader.StdId = StdID_High;
        HAL_CAN_AddTxMessage(&hcan2,&TxHeader,TxData_High,NULL);
    }


}

uint8_t can_rx_flag;
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    // 读取接收到的消息
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData_Low);
        // 设置接收标志
    can_rx_flag = 1;
}


