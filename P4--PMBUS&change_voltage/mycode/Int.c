/****************************************************************************************
  * @file    Int.c
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#include "Int.h"

void Initial_prepheral_(void)
{
	HAL_Init();               //库函数初始化
	SystemClock_Config_HSE(); //系统时钟初始化
	Init_TIM_Basic(TIM6);     //初始化定时器6, 16bit
	LED_GPIO_CONFIG();        //初始化LED控制IO
	TIM4_Init();              //初始化定时器4，PMBUS使用
	USART1_INT();             //串口1初始化
	ADC2_Init();              //ADC2初始化
	HRTIM_INT();              //高精度定时器初始化
}
























void IWDG_Init_A(void)
{
  IWDG_HandleTypeDef IWDG_Handler;
	
	__HAL_RCC_CLEAR_RESET_FLAGS();
	//Time_out=Prescaler*Reload/32
	IWDG_Handler.Instance=IWDG;
	IWDG_Handler.Init.Prescaler=IWDG_PRESCALER_64; //设置IWDG分频系数
	IWDG_Handler.Init.Reload=500; //重装载值
	IWDG_Handler.Init.Window=IWDG_WINDOW_DISABLE;
	HAL_IWDG_Init(&IWDG_Handler);
	
	WRITE_REG(IWDG->KR, IWDG_KEY_ENABLE);
}








