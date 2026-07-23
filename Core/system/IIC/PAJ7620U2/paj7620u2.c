#include "paj7620u2.h"
#include "paj7620u2_cfg.h"
#include "key.h"
#include "oled.h"
#include "iic.h"
#include "gpio.h"
#include "main.h"
#include <string.h>
//选择PAJ7620U2 BANK区域
void paj7620u2_selectBank(bank_e bank)
{
	switch(bank)
	{
		case BANK0: GS_Write_Byte(PAJ_REGITER_BANK_SEL,PAJ_BANK0);break;//BANK0寄存器区域
		case BANK1: GS_Write_Byte(PAJ_REGITER_BANK_SEL,PAJ_BANK1);break;//BANK1寄存器区域
	}
			
}
//PAJ7620U2唤醒
u8 paj7620u2_wakeup(void)
{ 
	u8 data=0x0a;
	GS_WakeUp();//唤醒PAJ7620U2
	Delay_Ms(5);//唤醒时间>400us
	GS_WakeUp();//唤醒PAJ7620U2
	Delay_Ms(5);//唤醒时间>400us
	paj7620u2_selectBank(BANK0);//进入BANK0寄存器区域
	data = GS_Read_Byte(0x00);//读取状态
	if(data!=0x20) return 0; //唤醒失败
	
	return 1;
}

//PAJ7620U2初始化
//返回值：0:失败 1:成功
u8 paj7620u2_init(void)
{
	u8 i;
	u8 status;
    status = paj7620u2_wakeup();//唤醒PAJ7620U2
	if(!status) return 0;
	paj7620u2_selectBank(BANK0);//进入BANK0寄存器区域
	for(i=0;i<INIT_SIZE;i++)
	{
		GS_Write_Byte(init_Array[i][0],init_Array[i][1]);//初始化PAJ7620U2
	}
    paj7620u2_selectBank(BANK0);//切换回BANK0寄存器区域
	
	return 1;
}
//主菜单
void paj7620u2_test_ui(void)
{
	printf("KE1 手势识别测试\r\n");
	printf("KE2 接近距离测试\r\n");
	
}
//手势识别测试
void Gesture_test(void)
{
	u8 i;
	u8 status;
	u8 key;
	u8 data[2]={0x00};
	u16 gesture_data;
	u8 ledflash=0;
	printf("手势识别测试\r\n");
	paj7620u2_selectBank(BANK0);//进入BANK0寄存器区域
	for(i=0;i<GESTURE_SIZE;i++)
	{
		GS_Write_Byte(gesture_arry[i][0],gesture_arry[i][1]);//手势识别模式初始化
	}
	paj7620u2_selectBank(BANK0);//切换回BANK0寄存器区域
	i=0;
	while(1)
	{
		key = KEY_GetVal();
		if(key==2)
		{
			GS_Write_Byte(PAJ_SET_INT_FLAG1,0X00);//关闭手势识别中断输出
			GS_Write_Byte(PAJ_SET_INT_FLAG2,0X00);
			break;
		}
		status = GS_Read_nByte(PAJ_GET_INT_FLAG1,2,&data[0]);//读取手势状态
		if(!status)
		{
			gesture_data =(u16)data[1]<<8 | data[0];
			if(gesture_data) 
			{
				switch(gesture_data)
				{
					case GES_UP:  //向上  		
						OLED_Display_str(10,2,8,16,"      UP     ");
						printf("向上 Up\r\n");            
						ledflash=1;     
						break; 
					case GES_DOWM:  //向下
						OLED_Display_str(10,2,8,16,"     Dowm     ");						        
						printf("向下 Dowm\r\n");          
						ledflash=1;      
						break; 
					case GES_LEFT: //向左 								
						OLED_Display_str(10,2,8,16,"     Left     ");		
            HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin, GPIO_PIN_SET);//开启蜂鸣器
						printf("向左 Left\r\n");          
						ledflash=1;      
						break; 
					case GES_RIGHT:  //向右	
						OLED_Display_str(10,2,8,16,"     Right   ");							      
						printf("向右 Right\r\n");    
            HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin, GPIO_PIN_RESET);//关闭蜂鸣器          
						ledflash=1;      
						break; 
					case GES_FORWARD:  //向前							
						OLED_Display_str(10,2,8,16,"    Forward   ");	      
						printf("向前 Forward\r\n");       
						ledflash=1;     
						break; 
					case GES_BACKWARD: //向后 		
						OLED_Display_str(10,2,8,16,"   Backward   ");       
						printf("向后 Backward\r\n");     
						ledflash=1;     
						break; 
					case GES_CLOCKWISE:   //顺时针			
						OLED_Display_str(10,2,8,16,"  Clockwise    ");					
						printf("顺时针 Clockwise\r\n");     
						ledflash=1;     
						break;
					case GES_COUNT_CLOCKWISE:  //逆时针 			
						OLED_Display_str(10,2,8,16,"AntiClockwise");
						printf("逆时针 AntiClockwise\r\n"); 
						ledflash=1;      
						break; 
					case GES_WAVE: 		
						OLED_Display_str(10,2,8,16,"     Wave   ");											
						printf("挥动 Wave\r\n");          
						ledflash=1;     
						break; //挥动
					default:  ledflash=0; break;
				}
				if(ledflash)//DS1闪烁
				{   
					ledflash=0;
				}	
			}
		}
	}
}
//接近检测测试
void Ps_test(void)
{
	u8 i;
	u8 key;
	u8 data[2]={0x00};
	u8 obj_brightness=0;
	u16 obj_size=0;
	u8 buff[20];
	printf("接近检测测试\r\n");
	OLED_Display_str(10,2,8,16,"               ");	
	OLED_Display_str(10,2,8,16,"ld:");	
	OLED_Display_str(10+8*7,2,8,16,"dx:");	
	paj7620u2_selectBank(BANK0);//进入BANK0寄存器区域
	for(i=0;i<PROXIM_SIZE;i++)
	{
		GS_Write_Byte(proximity_arry[i][0],proximity_arry[i][1]);//接近距离模式初始化
	}
	paj7620u2_selectBank(BANK0);//切换回BANK0寄存器区域
	i=0;
	while(1)
	{	
		key = KEY_GetVal();
		if(key==1) break;
		
		obj_brightness = GS_Read_Byte(PAJ_GET_OBJECT_BRIGHTNESS);//读取物体亮度
		data[0] = GS_Read_Byte(PAJ_GET_OBJECT_SIZE_1);//读取物体大小
		data[1] = GS_Read_Byte(PAJ_GET_OBJECT_SIZE_2);
		obj_size = ((u16)data[1] & 0x0f)<<8 | data[0];
		printf("亮度: %d\r\n",obj_brightness);
    printf("大小: %d\r\n",obj_size);
		sprintf((char *)buff,"ld,%d,dx,%d",obj_brightness,obj_size);
		Delay_Ms(100);
		sprintf((char *)buff,"%3d",obj_brightness);
		OLED_Display_str(10+8*3,2,8,16,buff);	
		sprintf((char *)buff,"%3d",obj_size);
		OLED_Display_str(10+8*10,2,8,16,buff);	
	}
}

//PAJ7620U2传感器测试
void paj7620u2_sensor_test(void)
{   
//    paj7620u2_test_ui();//主菜单显示
    OLED_Display_str(0,0,8,16,(u8 *)"                ");
    OLED_Display_font(32,0,16,4);//手
    OLED_Display_font(32+16,0,16,5);//势
    OLED_Display_font(32+16*2,0,16,6);//识
    OLED_Display_font(32+16*3,0,16,7);//别
	 while(1)
	 {
       Gesture_test();   
	 }
}
