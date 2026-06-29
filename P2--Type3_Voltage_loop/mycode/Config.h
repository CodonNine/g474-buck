/****************************************************************************************
  * @file    Config.h
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#ifndef __CONFIG_H__ 
#define __CONFIG_H__

/******************************IO口配置***************************************

串口通信IO配置

	PA2   USART2_TX  		串口接发送           
	PA3   USART2_RX  		串口发接收 			 		 

********************************************
SPI接口

 PB12    SPI2_NSS     
 PB13    SPI2_CLK     
 PB14    SP12_MISO    
 PB15    SP12_MOSI   

USB接口

 PA11    USB_DM
 PA12    USB_DP
********************************************
 LED控制IO
 
 PB0     RED          
 PB1     GREEN       
 PB2     BLUE         
 
PWM输出IO配置
 
 PA8     HRTIM_CHA1  推挽输出             设置AF_13
 PA9     HRTIM_CHA2  推挽输出             设置AF_13

ADC检测IO配置
              
 PA1   ADC12_IN2     模拟    Iout_detc
 PA6   ADC2_IN3      模拟    Vout_detc
 PA7   ADC2_IN4      模拟    Vin_detc

DAC 配置
  
	PA4          DAC1_CH1
  DAC1_OUT1    接入COMP3_INM  INM_SEL=101

比较器接口
  PA0          COMP3_INP

调试接口

  PA13   SWDIO
	PA14   SWCLK

其它未用到的IO：配置为推挽输出低电平

**********************************************/

#endif
