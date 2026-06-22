#include "stm32f10x.h"
#include "delay.h"
#include "stdio.h"
#include "string.h"
#include "led.h"
#include "key.h"
#include "usart1.h"
#include "bsp_lcd.h"
#include "dht11.h"
#include "beep.h"
#include "rgb.h"
#include "motor.h"
#include "my1680.h"
#include "wifi.h"
#include "rtc.h"
#include "car.h"
int socks = 0;
extern int tcpflag;
extern const unsigned char gImage_pic[153600];
int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断分组
  SysTick_Config(72000);//系统滴答定时器初始化
	Led_Config();//LED初始化
	Key_Config();//按键初始化
	Usart1_Config(115200);//串口1初始化
	Beep_Config();//蜂鸣器初始化
	Rgb_Config();//RGB灯珠初始化
	Motor_Config(20000,72);//震动马达初始化
	My1680_Config();//MY1680初始化
	TFTLCD_Init();//屏幕初始化
	LCD_ShowPicture(20,30,200,200,(uint8_t *)gImage_car);//显示图片
	LCD_ShowStringAndHz(72,0,96,16,16,(u8*)"河南理工大学",0);//显示汉字
	LCD_ShowStringAndHz(72,17,96,16,16,(u8*)"123456",0);//显示数字
	printf("河南理工大学\r\n");
	RTC_Config();//RTC初始化函数
	socks = Wifi_Initialization(WIFI_NAME,WIFI_PASWD);//连接热点
	if(socks==0)
	{
		Delay_ms(3000);
		LCD_Clear(WHITE);
		LCD_ShowStringAndHz(80,10,128,16,16,(u8*)"开启疲劳监测",0);
	}
	u8 keyvalue = 0;
	//Play_42(66,1);//第一个参数文件夹号，第二个参数歌曲编号
	while(1)
  {
		
		Led_Flow();
		if(Wifi_Time>50)
		{
			if(tcpflag==1)
			{
				Wifi_Data_Parse();//数据分析
			}
			Wifi_Time = 0;
		}
		if(Publish_Time>5)
		{
			if(tcpflag==1)
			{
				DatatoBaFa();//数据上报
			}
			Publish_Time = 0;
		}
		if(Rtc_Time>1000)
		{
		
			GetRtcTime();//显示时间
			Rtc_Time = 0;
		}
		
		
		
		
		
		if(Key_Time>10)
		{
			keyvalue=Get_Keyvalue();
			Key_Time = 0;
		}	
		if(Dht_Time>1000)
		{
			DHT11_GetValue();//获取温湿度数据
			Dht_Time = 0;
		}
		
		if(keyvalue==1)
		{
			BEEP_ON;
			R_ON;
			LED4_ON;
			Motor_Start(900);//启动震动马达
		}else if(keyvalue==2)
		{
			BEEP_OFF;
			R_OFF;
			Motor_Stop();
		}
		
	}
}









