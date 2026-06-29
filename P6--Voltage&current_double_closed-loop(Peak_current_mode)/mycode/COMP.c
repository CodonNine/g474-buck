#include "COMP.h"
/****************************************************************************************
  * @file    COMP.c
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/
//比较器接口
//        COMP_3_IN+  接 Ipeak ，   PA0
//	      COMP_3_IN-  接 DAC1_OUT1  PA4      
DAC_HandleTypeDef      DAC_1_Handler;
COMP_HandleTypeDef     COMP3_InitStruct;
void COMP3_Config(void)
{
	
	DAC_ChannelConfTypeDef DAC1_CH1;
	GPIO_InitTypeDef       GPIO_InitStruct;

  __HAL_RCC_GPIOA_CLK_ENABLE();			//开启GPIOB时钟
	__HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();
	__HAL_RCC_DAC1_CLK_ENABLE();
	
		//IN_P
	GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG ;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;																				//速度设置为最高
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_4;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	DAC_1_Handler.Instance = DAC1;																											//DAC1
	HAL_DAC_Init(&DAC_1_Handler);																											  //初始化DAC
	
  DAC1_CH1.DAC_HighFrequency     = DAC_HIGH_FREQUENCY_INTERFACE_MODE_ABOVE_160MHZ;    //DAC时钟选择
  DAC1_CH1.DAC_DMADoubleDataMode = DISABLE;                                           //双重数据模式（高带宽模式）关闭
  DAC1_CH1.DAC_SignedFormat      = DISABLE;																					  //有符号模式关闭
  DAC1_CH1.DAC_SampleAndHold     = DAC_SAMPLEANDHOLD_DISABLE;                         //关闭采样保持
  DAC1_CH1.DAC_Trigger           = DAC_TRIGGER_NONE;                                  //不需要外部触发
  DAC1_CH1.DAC_OutputBuffer      = DAC_OUTPUTBUFFER_ENABLE;                           //DAC输出缓冲器打开
  DAC1_CH1.DAC_UserTrimming      = DAC_TRIMMING_FACTORY;                              //工厂矫正模式
	DAC1_CH1.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_ENABLE;                     //不允许内部连接DAC1_CH1
  HAL_DAC_ConfigChannel(&DAC_1_Handler, &DAC1_CH1, DAC_CHANNEL_1);                    //初始化
  HAL_DACEx_SelfCalibrate(&DAC_1_Handler, &DAC1_CH1, DAC_CHANNEL_1);									//矫正
	HAL_DAC_Start(&DAC_1_Handler,DAC_CHANNEL_1); 																				//开启DAC通道1  
	HAL_DAC_SetValue(&DAC_1_Handler,DAC_CHANNEL_1,DAC_ALIGN_12B_R,500);                //DAC测试点：输出1.65V
	
  COMP3_InitStruct.Instance = COMP3;
  COMP3_InitStruct.Init.InputPlus = COMP_INPUT_PLUS_IO1;
  COMP3_InitStruct.Init.InputMinus = COMP_INPUT_MINUS_DAC1_CH1;
  COMP3_InitStruct.Init.OutputPol = COMP_OUTPUTPOL_NONINVERTED;
  COMP3_InitStruct.Init.Hysteresis = COMP_HYSTERESIS_40MV;
  COMP3_InitStruct.Init.BlankingSrce = COMP_BLANKINGSRC_NONE;
  COMP3_InitStruct.Init.TriggerMode = COMP_TRIGGERMODE_NONE;
  COMP3_InitStruct.Init.DeglitcherMode = COMP_DEGLITCHER_DISABLED;
  HAL_COMP_Init(&COMP3_InitStruct);
	HAL_COMP_Start(&COMP3_InitStruct);
	
//	__HAL_COMP_COMP3_EXTI_ENABLE_RISING_FALLING_EDGE(); 
//	HAL_NVIC_SetPriority(COMP1_2_3_IRQn,1,1); //抢占优先级为1，子优先级为1
//  HAL_NVIC_EnableIRQ(COMP1_2_3_IRQn); //使能中断线13
}

//void COMP1_2_3_IRQHandler(void)
//{
// if(__HAL_COMP_COMP3_EXTI_GET_FLAG()==SET)
// {
//	 if(HAL_COMP_GetOutputLevel(&COMP3_InitStruct)==COMP_OUTPUT_LEVEL_LOW)HRTIM1->sCommonRegs.ODISR |= HRTIM_OUTPUT_TA1;
//	 if(HAL_COMP_GetOutputLevel(&COMP3_InitStruct)==COMP_OUTPUT_LEVEL_HIGH)HRTIM1->sCommonRegs.OENR |= HRTIM_OUTPUT_TA2;
//   __HAL_COMP_COMP3_EXTI_CLEAR_FLAG();
// }	      
//}



