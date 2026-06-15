#include "stm32f10x.h"
void MYCAN_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1,ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);

    CAN_InitTypeDef CAN_InitStructure;
    CAN_InitStructure.CAN_ABOM=DISABLE;
    CAN_InitStructure.CAN_AWUM=DISABLE;
    CAN_InitStructure.CAN_BS1=CAN_BS1_2tq;
    CAN_InitStructure.CAN_BS2=CAN_BS2_3tq;
    CAN_InitStructure.CAN_Mode=CAN_Mode_Normal;
    CAN_InitStructure.CAN_NART=DISABLE;
    CAN_InitStructure.CAN_Prescaler=48;
    CAN_InitStructure.CAN_RFLM=DISABLE;
    CAN_InitStructure.CAN_SJW=CAN_SJW_2tq;
    CAN_InitStructure.CAN_TTCM=DISABLE;
    CAN_InitStructure.CAN_TXFP=DISABLE;
    CAN_Init(CAN1,&CAN_InitStructure);

    CAN_FilterInitTypeDef CAN_FilterInitStructure;
    CAN_FilterInitStructure.CAN_FilterActivation=ENABLE;
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment=CAN_Filter_FIFO0;
    CAN_FilterInitStructure.CAN_FilterIdHigh=0x100<<5;
    CAN_FilterInitStructure.CAN_FilterIdLow=0x300<<5;
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh=0x500<<5;
    CAN_FilterInitStructure.CAN_FilterMaskIdLow=0x700<<5;
    CAN_FilterInitStructure.CAN_FilterMode=CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterNumber=0;
    CAN_FilterInitStructure.CAN_FilterScale=CAN_FilterScale_16bit;
    CAN_FilterInit(&CAN_FilterInitStructure);
}

void MYCAN_Transmit(CanTxMsg *TxMessage)
{
    uint8_t TransmitStatusMailbox=CAN_Transmit(CAN1,TxMessage);
    while(CAN_TransmitStatus(CAN1,TransmitStatusMailbox)!=CAN_TxStatus_Ok){}
}
uint8_t MYCAN_ReceiveFlag(void)
{
    if(CAN_MessagePending(CAN1,CAN_FIFO0))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void MYCAN_Receive(CanRxMsg *RxMessage)
{
    CAN_Receive(CAN1,CAN_FIFO0,RxMessage);
}
