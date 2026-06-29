#include "RGB.h"

/****************************************************************************************
  * @file    RGB.c
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
/***********************************************************************************/
//控制LED的IO口可以参考原理图或者Config.h文件
// PB0     RED          
// PB1     GREEN       
// PB2     BLUE      
/***********************************************************************************/
void LED_GPIO_CONFIG(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;                         //定义结构体
	
	__HAL_RCC_GPIOB_CLK_ENABLE();			                        //开启GPIOB时钟
	
	GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2;   //选择IO管脚
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;              //选择推挽输出
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);                   //初始化
	 
  Red_ON();     Delay_ms(500);                              //点亮红色LED
}

void Red_ON(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);       //PB0输出低电平0.0V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);         //PB1输出低电平3.3V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_SET);         //PB1输出低电平3.3V
}


void Green_ON(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);       //PB1输出低电平0.0V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);         //PB0输出低电平3.3V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);         //PB1输出低电平3.3V
}

void Blue_ON(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);       //PB1输出低电平0.0V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);         //PB0输出低电平3.3V
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_SET);         //PB1输出低电平3.3V
}



