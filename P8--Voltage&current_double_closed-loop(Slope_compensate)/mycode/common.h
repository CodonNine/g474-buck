/****************************************************************************************
  * @file    common.h
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
#ifndef _COMMON_H
#define _COMMON_H

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"
#include "stm32g4xx_nucleo.h"
#include "stm32g474xx.h"
#include "clock_config.h"
#include "delay.h"
#include "Config.h"
#include "Int.h"
#include "ADC.h"
#include "HRTIM.h"
#include "state_machine.h"
#include "RGB.h"
#include "type3.h"
#include "COMP.h"
#include "DAC.h"

#define CCMRAM  __attribute__((section("ccmram")))
#define Error_Handler()    while(1);

#define Set_485_Receive_data_state  GPIOB->BRR = (uint32_t)GPIO_PIN_5    //RE_DE设置为低电平
#define Set_485_Sent_data_state     GPIOB->BSRR = (uint32_t)GPIO_PIN_5   //RE_DE设置为高电平

#endif 
