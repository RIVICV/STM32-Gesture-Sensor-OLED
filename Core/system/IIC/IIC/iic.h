#ifndef _IIC_H
#define _IIC_H
#include "main.h"
#include "gpio.h"
#include "delay.h"
#include "paj7620u2.h"
#define IIC_SCL(x) HAL_GPIO_WritePin(IIC_SCL_GPIO_Port,IIC_SCL_Pin,(GPIO_PinState)x)
#define IIC_SDA_IN HAL_GPIO_ReadPin(IIC_SDA_GPIO_Port,IIC_SDA_Pin)
#define IIC_SDA_OUT(x) HAL_GPIO_WritePin(IIC_SDA_GPIO_Port,IIC_SDA_Pin,(GPIO_PinState)x)
#define IIC_SDA_OUT_MODE() {GPIOB->CRL&=0x0FFFFFFF;GPIOB->CRL|=0x30000000;}
#define IIC_SDA_IN_MODE() {GPIOB->CRL&=0x0FFFFFFF;GPIOB->CRL|=0x80000000;}
void IIC_Start(void);//起始信号
void IIC_Stop(void);//停止信号
void IIC_Send_Ack(u8 ack);//发送应答信号
u8 IIC_Check_ACK(void);//检测应答信号
void IIC_Send_Byte(u8 txd);//发送一字节
u8 IIC_ReadByte(void);//接收一字节

void GS_WakeUp(void);//唤醒PAJ7620
u8 GS_Write_Byte(u8 REG_Address,u8 REG_data);//写1字节数据
u8 GS_Read_Byte(u8 REG_Address);//PAJ7620U2读一个字节数据
u8 GS_Read_nByte(u8 REG_Address,u16 len,u8 *buf);//PAJ7620U2读n个字节数据
#endif
