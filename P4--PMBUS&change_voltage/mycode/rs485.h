#ifndef __RS485_H
#define __RS485_H
#include "common.h"

/****************************************************************************************
  * @file    rs485.h
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#define Power_board_address         0xAA       //电源板地址
#define Re_485   GPIOB->BRR  = GPIO_PIN_5; //接收状态
#define De_485   GPIOB->BSRR = GPIO_PIN_5; //发送状态

void USART1_INT(void);
void Send_data_to_PC(UART_HandleTypeDef *huart,uint32_t *pData,uint32_t count_data);
void TIM4_Init(void);
void MODS_Poll(void);
void MODS_AnalyzeApp(void);
void Get_crc1(void);
uint16_t CRC16 ( uint8_t *arr_buff, uint8_t len);


/******************************************************


寄存器定义


*/

/******************************************************                                 设定输出电压
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出电压值
# AA 06 01 02 2E E0 CRC1 CRC2   设定输出电压12000mV(0x2EE0)
# 从机返回
# AA 06 01 02 00 01 CRC1 CRC2   返回指令
*/
#define Reg_Vset_Hbyte         			0x01   		 //设定输出电压    高字节
#define Reg_Vset_Lbyte         			0x02  		 //设定输出电压    低字节
#define Reg_vset                    0x0102




/******************************************************                                 设定输出电流
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出电流值
# AA 06 03 04 13 88 CRC1 CRC2   设定输出电流5000mA(0x1388)
# AA 06 03 04 00 01 CRC1 CRC2   返回指令
*/
#define Reg_Iset_Hbyte         			0x03   		 //设定输出电流    高字节
#define Reg_Iset_Lbyte         			0x04       //设定输出电流    低字节
#define Reg_Iset                    0x0304




/******************************************************                                 设定过压保护点
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定过压保护点
# AA 06 04 05 34 BC CRC1 CRC2   设定过压保护点13500mV(0x34BC)
# AA 06 04 05 00 01 CRC1 CRC2   返回指令
*/
#define Reg_OVP_set_Hbyte      			0x05       //设定OVP         高字节
#define Reg_OVP_set_Lbyte      			0x06       //设定OVP         低字节
#define Reg_OVP_set                 0x0506



/******************************************************                                 设定过流保护点
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定过流保护点
# AA 06 07 08 27 10 CRC1 CRC2   设定输出电流10000mA(0x2710)
# AA 06 07 08 00 01 CRC1 CRC2   返回指令
*/
#define Reg_OCP_set_Hbyte      			0x07       //设定OCP         高字节
#define Reg_OCP_set_Lbyte      			0x08       //设定OCP         低字节
#define Reg_OCP_set                 0x0708







/******************************************************                                  读输出电压
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取输出电压值
# AA 01 09 A0 00 02 CRC1 CRC2   读取输出电压
# 从机返回
# AA 01 02 2E E0 CRC1 CRC2   当前电压值：12000mV
*/
#define Reg_vout_Hbyte  						0x09       //读取输出电压    高字节
#define Reg_vout_Lbyte  						0xA0       //读取输出电压    低字节  
#define Reg_vout                    0x09A0




/******************************************************                                  读输出电流
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读输出电流值
# AA 01 A1 A2 00 02 CRC1 CRC2   读取输出电流
# 从机返回
# AA 01 02 13 88 CRC1 CRC2    当前电流值5000mA
*/
#define Reg_iout_Hbyte  						0xA1       //读取输出电流    高字节
#define Reg_iout_Lbyte  						0xA2       //读取输出电流    低字节
#define Reg_iout                    0xA1A2









/******************************************************                                  读OVP状态
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取OVP状态
# AA 01 A3 A4 00 02 CRC1 CRC2   读OVP状态
# 从机返回
# AA 01 02 00 08 CRC1 CRC2      无OVP
# AA 01 02 00 03 CRC1 CRC2      有OVP
*/
#define Reg_OVP_state_HByte  				0xA3       //读取输出OVP状态  
#define Reg_OVP_state_LByte  				0xA4       //读取输出OVP状态  
#define Reg_OVP_state               0XA3A4





/******************************************************                                   读OCP状态
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取OCP状态
# AA 01 A5 A6 00 02 CRC1 CRC2   读OCP状态
# 从机返回
# AA 01 02 00 08 CRC1 CRC2      无OCP
# AA 01 02 00 03 CRC1 CRC2      有OCP
*/
#define Reg_OCP_state_HByte  				0xA5       //读取输出OCP状态 
#define Reg_OCP_state_LByte  				0xA6       //读取输出OCP状态 
#define Reg_OCP_state               0XA5A6





/******************************************************                                   设定电压零点
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定电压原点
# AA 06 A7 A8 00 64 CRC1 CRC2   设定电压0点为100mV（0x0064）
# AA 06 A7 A8 00 01 CRC1 CRC2   返回指令
*/
#define Reg_voltage_zero_Hbyte  		0xA7       //设定输出电压零点高字节
#define Reg_voltage_zero_Lbyte  		0xA8       //设定输出电压零点低字节
#define Reg_voltage_zero            0xA7A8






/******************************************************                                   设定电压满刻度
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出满刻度值
# AA 06 A9 B0 34 BC CRC1 CRC2   设定满刻度值：13500（0x34BC）
# AA 06 A9 B0 00 01 CRC1 CRC2   返回指令
*/
#define Reg_voltage_full_Hbyte  		0xA9       //设定输出电压满刻度高字节
#define Reg_voltage_full_Lbyte  		0xB0       //设定输出电压满刻度字节
#define Reg_voltage_full            0xA9B0     




/******************************************************                                    设定电流0点
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出电流0点
# AA 06 B1 B2 00 64 CRC1 CRC2   设定输出电流0点100mA(0x64)
# AA 06 B1 B2 00 01 CRC1 CRC2   返回指令
*/
#define Reg_current_zero_Hbyte  		0xB1       //设定输出电流零点高字节
#define Reg_current_zero_Lbyte  		0xB2       //设定输出电流零点低字节
#define Reg_current_zero            0xB1B2




/******************************************************                                    设定电流满刻度
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定电流满刻度
# AA 06 B3 B4 27 10 CRC1 CRC2   设定输出电流满刻度(0x2710)
# AA 06 B3 B4 00 01 CRC1 CRC2   返回指令
*/
#define Reg_current_full_Hbyte  		0xB3       //设定输出电流满刻度高字节
#define Reg_current_full_Lbyte  		0xB4       //设定输出电流满刻度低字节
#define Reg_current_full            0xB3B4




/******************************************************                                      读取风扇转速
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取风扇转速
# AA 01 B5 B6 00 02 CRC1 CRC2   读取风扇转速
# 从机返回
# AA 01 02 02 58 CRC1 CRC2      当前风扇转速：600转/分（0x0258）
*/
#define Reg_Fan_speed_Hbyte  				0xB5       //读取风扇转速高字节
#define Reg_Fan_speed_Lbyte  				0xB6       //读取风扇转速低字节
#define Reg_Fan_speed               0xB5B6 






/******************************************************                                       设定风扇转速
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定风扇转速
# AA 06 B7 B8 03 E8 CRC1 CRC2   设定风扇转速：1000转/分（0x03E8）
# AA 06 B7 B8 00 01 CRC1 CRC2   返回指令
*/
#define Reg_Fan_speed__set_Hbyte  	0xB7       //设定风扇转速高字节
#define Reg_Fan_speed_set_Lbyte  		0xB8       //设定风扇转速低字节
#define Reg_FAN_speed_set           0XB7B8






/******************************************************                                        设定输出开关
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：设定输出开关
# AA 06 17 18 00 01 CRC1 CRC2   设定输出打开
# AA 06 17 18 00 10 CRC1 CRC2   设定输出关闭
# AA 06 17 18 00 01 CRC1 CRC2   返回指令
*/
#define Reg_swl_ctl_Hbyte      			0x17       //设定开关         高字节
#define Reg_swl_ctl_Lbyte      			0x18       //设定开关         低字节
#define Reg_swl_ctl_set             0x1718     //








/******************************************************                                           读取过压保护值
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取过压保护值
# AA 01 19 1A 00 02 CRC1 CRC2   读取
# 从机返回
# AA 01 02 2E E0 CRC1 CRC2   当前过压保护值：12000mV
*/
#define Reg_OV_Hbyte  							0x19       //读取输出电压    高字节
#define Reg_OV_Lbyte  							0x1A       //读取输出电压    低字节  
#define Reg_OV_Value                0x191A




/******************************************************                                           读电流保护值
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取过流保护值
# AA 01 1B 1C 00 02 CRC1 CRC2   读取
# 从机返回
# AA 01 02 13 88 CRC1 CRC2    当前过流保护值5000mA
*/
#define Reg_OC_Hbyte  							0x1B       //读取输出电流    高字节
#define Reg_OC_Lbyte  							0x1C       //读取输出电流    低字节
#define Reg_OC_value                0x1B1C



/******************************************************                                          写EEPROM
# AA 电源板地址
# 06写:单字节指令格式
# 指令示例：写EEPROM
# AA 06 C0 C1 AA 55 CRC1 CRC2   在EEPROM起始地址写入 0xAA 和0x55两个字节
# AA 06 C0 C1 00 01 CRC1 CRC2   返回指令
*/
#define Reg_EEPROM_Hbyte       			0xC0       //读取EEPROM起始高字节
#define Reg_EEPROM_Lbyte  			    0xC1       //读取EEPROM起始低字节
#define Reg_EEPROM_start            0xC0C1          


/*
# EEPROM功能按照自己需求定义，不在赘述
*/



/************************************************************************


温度计算公式±200℃，精度0.1℃
示例1：55.2℃  
      (55.2*10+1000)   =1552(=0x0610)
示例2：-55.2℃
     (-55.2*10+1000)  =448(0x01C0)



*/


/******************************************************温度信息                                     读温度1
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取Temperature1
# AA 01 51 52 00 02 CRC1 CRC2   读温度1
# 从机返回
# AA 01 02 06 10 CRC1 CRC2      温度1：55.2℃   计算方法：(0x0610-1000)=(1552-1000)/10=55.2
*/
#define Reg_Temperature_1_Hbyte  		0x51       //读取输出OCP状态 
#define Reg_Temperature_1_Lbyte  	  0x52       //读取输出OCP状态 
#define Reg_Temperature_1           0X5152





/******************************************************温度信息                                      读温度2
# AA 电源板地址
# 01读:单字节指令格式
# 指令示例：读取Temperature2
# AA 01 53 54 00 02 CRC1 CRC2   读温度2
# 从机返回
# AA 01 02 01 C0 CRC1 CRC2      温度2：-55.2℃   计算方法：(0x01C0-1000)=(448-1000)/10=-55.2
*/
#define Reg_Temperature_2_Hbyte  		0x53       //读取输出OCP状态 
#define Reg_Temperature_2_Lbyte  	  0x54       //读取输出OCP状态 
#define Reg_Temperature_2           0X5354




/***************************




Modbus协议的其它指令可以按需添加，只要能完成数据传输即可





*/
#endif
