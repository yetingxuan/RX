#ifndef __MYCAN_H
#define __MYCAN_H
void MYCAN_Init(void);
void MYCAN_Transmit(CanTxMsg *TxMessage);
uint8_t MYCAN_ReceiveFlag(void);
void MYCAN_Receive(CanRxMsg *RxMessage);
#endif
