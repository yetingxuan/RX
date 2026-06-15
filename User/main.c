#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "mycan.h"
#include "mycan.h"
#include "PWM.h"
CanRxMsg RxMessage;
uint16_t Angle;
int main(void)
{
	OLED_Init();
	MYCAN_Init();
	PWM_Init();
	OLED_ShowString(1,8,"RX");
	OLED_ShowString(2,1,"ID:");
	OLED_ShowString(3,1,"DATA:");
	while (1)
	{
		if (MYCAN_ReceiveFlag())
		{
			MYCAN_Receive(&RxMessage);
			if(RxMessage.StdId==0x003)
			{
				OLED_ShowHexNum(2,8,RxMessage.StdId,3);
				OLED_ShowHexNum(3,8,RxMessage.Data[0],2);
			}
			else if (RxMessage.StdId==0x777)
			{
				OLED_ShowHexNum(4,8,RxMessage.StdId,3);
				Angle+=100;
			}
			SERVE_setAngle(Angle);
		}
		
	}
}
