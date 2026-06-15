#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "mycan.h"
#include "mycan.h"
CanRxMsg RxMessage;
int main(void)
{
	OLED_Init();
	MYCAN_Init();
	OLED_ShowString(1,8,"RX");
	OLED_ShowString(2,1,"ID:");
	OLED_ShowString(3,1,"DATA:");
	while (1)
	{
		if (MYCAN_ReceiveFlag())
		{
			MYCAN_Receive(&RxMessage);
			OLED_ShowHexNum(2,8,RxMessage.StdId,3);
			OLED_ShowHexNum(3,8,RxMessage.Data[0],2);
		}
		
	}
}
