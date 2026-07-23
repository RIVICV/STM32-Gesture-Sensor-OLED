#include "iic.h"
/***************发送起始信号*************
*
*说明：时钟线为高电平时，数据线由高变低为起始信号
*******************************************/
void IIC_Start(void)
{
	//IIC_SDA_OUT_MODE();//输出模式
	IIC_SCL(1);
	IIC_SDA_OUT(1);
	DelayUs(2);
	IIC_SDA_OUT(0);
	DelayUs(2);
	IIC_SCL(0);//钳住IIC总线，准发送或者接收数据
}
/**************发送停止信号*****************
**
**说明：时钟线为高电平时，数据线由低变高为停止信号
************************************************/
void IIC_Stop(void)
{
	//IIC_SDA_OUT_MODE();//输出模式
	IIC_SCL(0);
	IIC_SDA_OUT(0);
	DelayUs(2);
	IIC_SCL(1);
	DelayUs(2);
	IIC_SDA_OUT(1);
	DelayUs(2);
}
/****************发送应答信号************
**u8 ack -- 0应答，1非应答
**
******************************************/
void IIC_Send_Ack(u8 ack)
{
	//IIC_SDA_OUT_MODE();//输出模式
	IIC_SCL(0);
	if(ack&0X01)
    {
        IIC_SDA_OUT(1);//非应答
    }
	else IIC_SDA_OUT(0);//应答
	DelayUs(2);
	IIC_SCL(1);//时钟线拉高，数据发送完成
	DelayUs(2);
	IIC_SCL(0);//时钟线拉低，准备下一次数据收发
}
/***************检测应答信号********************
**
**返回值：1，接收应答失败
					0，接收应答成功
************************************************/
u8 IIC_Check_ACK(void)
{
	u8 i=0;
	//IIC_SDA_IN_MODE();//输入模式
	IIC_SDA_OUT(1);
	IIC_SCL(0);
	DelayUs(2);
	IIC_SCL(1);
	while(IIC_SDA_IN)
	{
		i++;
		if(i>=255)return 1;//非应答
	}
	IIC_SCL(0);
	return 0;//应答
}
/***************发送一字节数据***************/
void IIC_Send_Byte(u8 txd)
{
	u8 i=0;
	//IIC_SDA_OUT_MODE();//输出模式
	for(i=0;i<8;i++)
	{
		IIC_SCL(0);
		if(txd&0X80)
        {
            IIC_SDA_OUT(1);
        }
		else IIC_SDA_OUT(0);
		DelayUs(2);
		IIC_SCL(1);
		DelayUs(2);
		txd<<=1;
	}
	IIC_SCL(0);//时钟线拉低，准备下一次数据收发
}
/**********************接收1字节数据****************/
u8 IIC_ReadByte(void)
{
	u8 i=0;
	u8 rxd=0;
	//IIC_SDA_IN_MODE();//输入模式
	for(i=0;i<8;i++)
	{
		IIC_SCL(0);
		DelayUs(2);
		IIC_SCL(1);
		rxd<<=1;
		if(IIC_SDA_IN)rxd|=0x01;
		DelayUs(2);
		
	}
	IIC_SCL(1);
	return rxd;
}
//PAJ7620U2写一个字节数据
u8 GS_Write_Byte(u8 REG_Address,u8 REG_data)
{
	IIC_Start();
	IIC_Send_Byte(PAJ7620_ID);
	if(IIC_Check_ACK())
	{
		IIC_Stop();//释放总线
		return 1;//没应答则退出

	}
	IIC_Send_Byte(REG_Address);
	IIC_Check_ACK();	
	IIC_Send_Byte(REG_data);
	IIC_Check_ACK();	
	IIC_Stop();
	return 0;
}

//PAJ7620U2读一个字节数据
u8 GS_Read_Byte(u8 REG_Address)
{
	u8 REG_data;
	IIC_Start();
	IIC_Send_Byte(PAJ7620_ID);//发写命令
	if(IIC_Check_ACK())
	{
		 IIC_Stop();//释放总线
		 return 0;//没应答则退出
	}		
	IIC_Send_Byte(REG_Address);
	IIC_Check_ACK();
	IIC_Start(); 
	IIC_Send_Byte(PAJ7620_ID|0x01);//发读命令
	IIC_Check_ACK();
	REG_data = IIC_ReadByte();
	IIC_Send_Ack(1);
	IIC_Stop();
	return REG_data;
}
//PAJ7620U2读n个字节数据
u8 GS_Read_nByte(u8 REG_Address,u16 len,u8 *buf)
{
	IIC_Start();
	IIC_Send_Byte(PAJ7620_ID);//发写命令
	if(IIC_Check_ACK()) 
	{
		IIC_Stop();//释放总线
		return 1;//没应答则退出
	}
	IIC_Send_Byte(REG_Address);
	IIC_Check_ACK();

	IIC_Start();
	IIC_Send_Byte(PAJ7620_ID|0x01);//发读命令
	IIC_Check_ACK();
	while(len)
	{
		if(len==1)
		{
			*buf = IIC_ReadByte();
			IIC_Send_Ack(1);
		}
		else
		{
			*buf = IIC_ReadByte();
			IIC_Send_Ack(0);
		}
		buf++;
		len--;
	}
	IIC_Stop();//释放总线
	return 0;
	
}

//PAJ7620唤醒
void GS_WakeUp(void)
{
	IIC_Start();
	IIC_Send_Byte(PAJ7620_ID);//发写命令
	IIC_Stop();//释放总线
}

