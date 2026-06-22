#include "wifi.h"
#include "string.h"
#include "usart1.h"
#include "stdio.h"
#include "stdlib.h"
#include "bsp_lcd.h"
#include "ctype.h"
#include "car1.h"
#include "car2.h"
#include "tcp.h"
#include "motor.h"
#include "dht11.h"
#define Delay_nms Delay_ms
__MESSAGE wifimessage;


//WIFI----串口5--USART
uint8_t wifi_data = 0;		//用于接收单个数据
uint16_t wifi_recv_count = 0;//用来记录接收数据的数量
uint16_t wifi_recv_len = 0;//用来保存接收完成后数据的长度
uint8_t wifi_SendData_buff[WIFI_MAX_BUFF_SIZE] = {0};//发送缓存区
uint8_t wifi_RecvData_buff[WIFI_MAX_BUFF_SIZE] = {0};//接收缓存区
int tcpflag = 0;//TCP状态
int bpflage = 0;//报警状态
//int L9Sflage = 0;//电机状态
int myflage = 0;
int bflage = 0;
int count = 0;
int l9s = 0;
int lnum = 0;
//int perstat = 0;//驾驶状态
int timeflag = 1;
void Wifi_Config(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 115200;//波特率
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//不开硬件控制流
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//发送器和接收器使能
	USART_InitStructure.USART_Parity = USART_Parity_No;//没有奇偶校验
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//1个停止位
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//8个数据位
	USART_Init(USART3, &USART_InitStructure);
	
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//打开USART3的RXNE中断
	USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);//打开空闲中断
	NVIC_SetPriority(USART3_IRQn, 1);
	NVIC_EnableIRQ(USART3_IRQn);
	
	USART_Cmd(USART3, ENABLE);//使能USART3
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	
	GPIOE->ODR  |= 0x1<<6;
}

void USART3_SendByte(uint8_t data)
{
	while(USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET) 
	{}
	USART_SendData(USART3,data);	
}

void Wifi_SendBuff(uint8_t * buff, uint16_t len)
{
	for(uint32_t i=0; i<len; i++) {
		USART3_SendByte(buff[i]);
	}
}

void Wifi_SendStr(char *str)
{
	while(*str != '\0') {
		USART3_SendByte(*str++);
	}
}

//3发送一定长度的字符串
void WifiSendbuff(uint8_t *str,uint8_t lenth)
{
	for(uint8_t i=0;i<lenth;i++)
	{
		USART3_SendByte(str[i]);
	}
}
/**
 * 功能：查找字符串中是否包含另一个字符串
 * 参数：
 *       dest：待查找目标字符串
 *       src：待查找内容
 *       retry_ms:查询超时时间
 * 返回值：查找结果  返回所查找字符串在整体字符串中的位置
 *						 = NULL  没有找到字符串		
 */
char * FindStr(char* dest, char* src, uint16_t retry_nms)
{
	while(retry_nms-- && strstr(dest, src) == NULL)
		Delay_nms(1);
	return strstr(dest, src);
}


//退出透传
void Wifi_CloseTransmission(void)
{
	Wifi_SendStr("+++");
	Delay_nms(500);
}

//打开透传
uint8_t Wifi_OpenTransmission(void)
{
	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
	Wifi_SendStr("AT+CIPMODE=1\r\n");
	if(FindStr((char*)wifi_RecvData_buff, "OK", 1000) != NULL)
		return 1;
	return 0;
}


//Wifi模块初始化		wifi名 SSID			密码 PWD
uint8_t Wifi_Initialization(char * SSID, char * PWD)
{
	int wifi_stat = 0;
wifi:
	LCD_ShowStringAndHz(64,230,260,320,16,(u8*)"Wifi 连接中..",0);
	char init_esp_buf[128] = {0};
	Wifi_Config();//配置底层串口
	Wifi_CloseTransmission();
	Delay_nms(1000);
	
	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
	Wifi_SendStr("AT\r\n");
	if(FindStr((char *)wifi_RecvData_buff, "OK", 200) != NULL)
		printf("检测到 esp8266\r\n");
	else{
		printf("没有检测到 esp8266\r\n");
		return 1;
	}
	Delay_nms(2000);
	
	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
	Wifi_SendStr("AT+CWMODE=1\r\n");
	if(FindStr((char *)wifi_RecvData_buff, "OK", 200) != NULL)
		printf("Station 设置成功\r\n");
	else{
		printf("Station 设置失败\r\n");
		return 2;
	}	
	Delay_nms(2000);
	
	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
	sprintf(init_esp_buf, "AT+CWJAP=\"%s\",\"%s\"\r\n ", SSID, PWD);
	Wifi_SendStr(init_esp_buf);
	Delay_nms(2000);
	
	if(FindStr((char *)wifi_RecvData_buff, "OK", 10000) != NULL)
	{
		printf("WIFI 连接成功\r\n");
		LCD_ShowStringAndHz(64,230,310,320,16,(u8*)"Wifi 连接成功",0);
	}
	else{
		printf("WIFI 连接失败\r\n");
		LCD_ShowStringAndHz(64,230,310,320,16,(u8*)"Wifi 连接失败",0);
		goto wifi;
		return 3;
	}
	Delay_ms(1000);
	wifi_stat = Wifi_ConnectServer("TCP",S_IP,S_PORT);
	if(wifi_stat==0)
	{
		tcpflag = 1;
		LCD_ShowStringAndHz(64,230,310,320,16,(u8*)"连接服务器成功",0);
	}
	else{
		LCD_ShowStringAndHz(64,230,310,320,16,(u8*)"连接服务器失败",0);
		return 4;
	}
//	Delay_nop_nms(1000);
	return 0;
}

/**
 * 功能：使用指定协议(TCP/UDP)连接到服务器
 * 参数：
 *         mode:协议类型 "TCP","UDP"
 *         ip:目标服务器IP
 *         port:目标是服务器端口号
 * 返回值：
 *         连接结果,非0连接成功,0连接失败
 * 说明： 
 *         失败的原因有以下几种(UART通信和ESP8266正常情况下)
 *         1. 远程服务器IP和端口号有误
 *         2. 未连接AP
 *         3. 服务器端禁止添加(一般不会发生)
 */

uint8_t Wifi_ConnectServer(char* mode, char* ip, uint16_t port)
{
//    Wifi_CloseTransmission();//确保退出之前的透传模式，避免干扰
    
    memset(wifi_SendData_buff, 0, WIFI_MAX_BUFF_SIZE);
    memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
    
    //发送连接服务器指令
    sprintf((char *)wifi_SendData_buff, "AT+CIPSTART=\"%s\",\"%s\",%d\r\n", mode, ip, port);
    Wifi_SendStr((char *)wifi_SendData_buff);
    if(FindStr((char *)wifi_RecvData_buff, "CONNECT", 8000) == NULL)
    {
        return 1; //服务器连接失败
    }
    
    //开启透传模式
    if(Wifi_OpenTransmission() == 0) 
    {
        return 2; //透传模式开启失败
    }
    
    memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE); 
    Delay_nms(500);
    Wifi_SendStr("AT+CIPSEND\r\n");//进入透传发送状态
    if(FindStr((char*)wifi_RecvData_buff, ">", 200) == NULL)
    {
        return 3; //透传发送状态切换失败
    }
    return 0; //所有步骤成功，连接建立
}



//uint8_t Wifi_ConnectServer(char* mode, char* ip, uint16_t port)
//{
////	Wifi_CloseTransmission();//退出透传
//	
//	memset(wifi_SendData_buff, 0, WIFI_MAX_BUFF_SIZE);
//	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
//	
//	sprintf((char *)wifi_SendData_buff, "AT+CIPSTART=\"%s\",\"%s\",%d\r\n", mode, ip, port);
//	Wifi_SendStr((char *)wifi_SendData_buff);
//	if(FindStr((char *)wifi_RecvData_buff, "CONNECT", 8000) == NULL)
//	{
////		return 0;
//	}
//	
//	//设置透传模式
//	if(Wifi_OpenTransmission() == 0) 
//	{
////		return 0;
//	}
//	
//	memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE); 
//	Delay_nms(500);
//	Wifi_SendStr("AT+CIPSEND\r\n");//开始处于透传发送状态
////	if(FindStr((char*)wifi_RecvData_buff, ">", 200) == NULL)
////	{
//////		return 0;
////	}
//	return 0;
//}


void USART3_IRQHandler(void)
{
	uint8_t data = 0;
	if(USART_GetFlagStatus(USART3, USART_FLAG_RXNE) == SET) {
		data = USART3->DR;//读取RX引脚收到的数据
		USART1->DR = data;
//		if(data == '\0')
//			data = '0';
		wifi_RecvData_buff[wifi_recv_count++] = data;
		wifimessage.rxover=0;
		
	}
	if(USART_GetFlagStatus(USART3, USART_FLAG_IDLE) == SET) {
		data = USART3->SR;
		data = USART3->DR;
		wifi_recv_len = wifi_recv_count;
		wifi_recv_count = 0;
		wifimessage.rxover=1;
	}
	
}

/**
 * 功能：向巴法云上传数据
 * 参数：
 *         mode:data需要上传的数据
 * 返回值：
 *         无
 * 说明： 
 *         无
 */
void DatatoBaFa(void)
{
//	u8 buff[100] = {0};
//	memset(buff,0,100);
//	sprintf((char *)buff,"%d#%d#%d\r\n",perstat,bpflage,L9Sflage);  
//	Wifi_SendStr((char *)buff);
	u8 buff[100] = {0};
    memset(buff, 0, 100);
	if(wifimessage.is_fatigue_detected)
	{
		sprintf((char *)buff, "#1#1#1#%d#",temp1);  // 疲劳状态：纯数字111
	}
	else {
		sprintf((char *)buff, "#0#0#0#%d#",temp1);  // 疲劳状态：纯数字111
	}
	// 调试打印：确认发送的原始数据
    printf("发送到服务器原始数据: %s\n", buff);
    Wifi_SendStr((char *)buff);
}


/**
 * 功能：解析 WiFi 数据，检测疲劳驾驶指令
 * 参数：
 *       data_buff：接收到的数据缓冲区
 *       data_len：数据长度
 * 返回值：无
 * 说明：
 *       1. 假设 PC 端发送的疲劳指令为 "FATIGUE_ALERT"
 *       2. 检测到指令后，设置 is_fatigue_detected = 1
 */

// 模拟手机震动效果（短脉冲+快速交替）
void SimulatePhoneVibration(void)
{
//    // 手机震动特征：短震+停+短震+停的循环，持续1-2秒
//    for(int i = 0; i < 30; i++)  // 循环5组震动
//    {
//        // 控制马达
//		Motor_Start(500);  
//		Delay_ms(50);  
//		Motor_Start(1000); 
//		Delay_ms(80);  
//    }
//	Motor_Stop();
	// 手机震动特征：短促震动与停顿快速交替，持续约1.5秒
    uint8_t i;
    // 循环8组震动-停顿（总时长约1.5秒）
    for(i = 0; i < 20; i++)
    {
        Motor_Start(1000);  // 高强度震动
        Delay_ms(60);       // 震动60ms（短促）
        Motor_Stop();       // 停止震动
        Delay_ms(40);       // 停顿40ms（短暂间隔）
    }
    
    // 最后一次稍长震动收尾（更贴近真实手机）
    Motor_Start(800);
    Delay_ms(100);
    Motor_Stop();
}
//void SimulatePhoneVibration(void)
//{
//    for(int i = 0; i < 8; i++)  // 更多次短震动
//    {
//        Motor_SetSpeed(1000);
//        Delay_ms(30);  // 更短的震动
//        Motor_SetSpeed(100);
//        Delay_ms(20);  // 更短的间隔
//    }
//}
// 修改解析函数，确保被调用且指令匹配

extern struct tm mytime;
int extractTime(const char *recvData) 
{
	printf("recvData:%s\r\n",recvData);
	int year, month, day, hour, minute,sec;
    // 检查输入有效性
    if (recvData == NULL || strlen(recvData) != 15) {
        return -1; // 格式错误
    }
    
    // 提取各时间字段
    char temp[5]; // 临时缓冲区
    
    // 提取年份 (前4位)
    strncpy(temp, recvData, 4);
    temp[4] = '\0';
	year = atoi(temp);
    // 提取月份 (5-6位)
    strncpy(temp, recvData + 4, 2);
    temp[2] = '\0';
    month = atoi(temp);
    
    // 提取日期 (7-8位)
    strncpy(temp, recvData + 6, 2);
    temp[2] = '\0';
    day = atoi(temp);
    
    // 提取小时 (9-10位)
    strncpy(temp, recvData + 8, 2);
    temp[2] = '\0';
    hour = atoi(temp);
    
    // 提取分钟 (11-12位)
    strncpy(temp, recvData + 10, 2);
    temp[2] = '\0';
    minute = atoi(temp);
    
    // 提取秒钟 (13-14位)
    strncpy(temp, recvData + 12, 2);
    temp[2] = '\0';
    sec = atoi(temp);
	printf("%d年%d月%d日%d时%d分%d秒\r\n",year, month, day, hour, minute,sec);
	mytime.tm_year = year-1900;
	mytime.tm_mon = month-1;
	mytime.tm_mday = day;
	mytime.tm_hour = hour;
	mytime.tm_min = minute;
	mytime.tm_sec = sec;
	Time_Adjust();
    return 0; // 提取成功
}




void Wifi_Data_Parse(void)
{
	
    // 仅接收完成标志位
    if(wifimessage.rxover == 1)
    {
        // 1. 清除标志位（避免重复解析同一份数据）
        wifimessage.rxover = 0;
//        printf("DATA:%s\r\n",wifi_RecvData_buff);
        // 2. 安全拷贝数据（防止越界）
        char recv_str[WIFI_MAX_BUFF_SIZE + 1] = {0};
        // 限制拷贝长度，避免缓冲区溢出
        uint16_t copy_len = (wifi_recv_len > WIFI_MAX_BUFF_SIZE) ? WIFI_MAX_BUFF_SIZE : wifi_recv_len;
        strncpy(recv_str, (char *)wifi_RecvData_buff, copy_len);
        recv_str[copy_len] = '\0';  // 手动添加字符串结束符
        
        // 3. 调试打印：查看实际收到的数据（关键！）
        printf("原始接收数据: %s (长度: %d)\r\n", recv_str, wifi_recv_len);
		if(timeflag == 1)
		{
			timeflag = 0;
			extractTime(recv_str);
		}	
        // 4. 匹配正确的指令（与PC端发送的字符串完全一致）
        if(strstr(recv_str, "FATIGUE_ALERT") != NULL) 
        {
			wifimessage.is_fatigue_detected = 1;
			if(myflage==0)
			{
				
				LCD_ShowPicture(20,30,200,200,(uint8_t *)gImage_car1);	//显示图片
				LCD_ShowStringAndHz(80,30,128,16,16,(u8 *)"驾驶状态:",0);
				LCD_ShowStringAndHz(150,30,128,16,16,(u8 *)"疲劳驾驶",0);
				printf("收到疲劳驾驶指令！\n");
				myflage = 1;
				bpflage = 1;
//				perstat = 1;
				Play_42(66,1);  // 假设是报警函数
				while(count!=10)
				{
					count++;
					bflage=!bflage;
					if(bflage)
					{
						BEEP_ON;
					}
					else{
						BEEP_OFF;
					}
					Delay_ms(80);
				}
				
				SimulatePhoneVibration();  // 调用手机震动模拟函数
//				while(l9s!=20)
//				{
//					l9s++;
//					Motor_SetSpeed(800);
//					Delay_ms(80);
//					Motor_SetSpeed(400);
//					Delay_ms(80);
//				}
//				l9s = 0;
				count = 0;
				
			}
			if(bflage)
			{
				BEEP_OFF;
			}
        } 
        else 
        {
			myflage = 0;
			bpflage = 0;
//			perstat = 0;
			LCD_ShowPicture(20,30,200,200,(uint8_t *)gImage_car2);	//显示图片
			LCD_ShowStringAndHz(80,30,128,16,16,(u8 *)"驾驶状态:",0);
			LCD_ShowStringAndHz(150,30,128,16,16,(u8 *)"正常驾驶",0);
            wifimessage.is_fatigue_detected = 0;
        }
        if(strstr(recv_str, "SERVER_DOWN")!= NULL)
		{
			LCD_Clear(WHITE);
			LCD_ShowPicture(10,10,230,200,(uint8_t *)gImage_tcp);	//显示图片
			LCD_ShowStringAndHz(70,220,230,16,16,(u8 *)"服务器异常",0);
//			timeflag = 1;
		}
        // 5. 清空接收缓冲区（准备下次接收）
        memset(wifi_RecvData_buff, 0, WIFI_MAX_BUFF_SIZE);
        wifi_recv_len = 0;
    }
	printf("Wifi_Data_Parse.................\r\n");
}

