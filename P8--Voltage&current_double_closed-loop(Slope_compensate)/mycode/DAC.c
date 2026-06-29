#include "DAC.h"

//DAC 配置
// PA4  DAC1_OUT1    接入COMP1_INM  INM_SEL=101  Verror 锯齿波
//	    COMP_1_IN-  接 DAC1_OUT1         做斜率补偿

DAC_HandleTypeDef      DAC_1_Handler;
void DAC1_Init(void)
{
	DAC_ChannelConfTypeDef DAC1_CH1;
	GPIO_InitTypeDef       GPIO_InitStruct;
	
  __HAL_RCC_GPIOA_CLK_ENABLE();			//开启GPIOB时钟
	__HAL_RCC_DAC1_CLK_ENABLE();      //使能DAC时钟
	
//	GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG ;
//  GPIO_InitStruct.Pull  = GPIO_NOPULL;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//  GPIO_InitStruct.Pin = GPIO_PIN_4;
//  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	DAC_1_Handler.Instance = DAC1;
	HAL_DAC_Init(&DAC_1_Handler); //初始化DAC
	
  DAC1_CH1.DAC_HighFrequency = DAC_HIGH_FREQUENCY_INTERFACE_MODE_ABOVE_160MHZ;
  DAC1_CH1.DAC_DMADoubleDataMode = DISABLE;
  DAC1_CH1.DAC_SignedFormat = DISABLE;
  DAC1_CH1.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
	DAC1_CH1.DAC_Trigger=DAC_TRIGGER_NONE;
  //DAC1_CH1.DAC_Trigger = DAC_TRIGGER_HRTIM_RST_TRG1;  
  //DAC1_CH1.DAC_Trigger2 = DAC_TRIGGER_HRTIM_STEP_TRG1;//DAC_TRIGGER_T3_TRGO;//STEP，
  DAC1_CH1.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  DAC1_CH1.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
	DAC1_CH1.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_ENABLE;
  HAL_DAC_ConfigChannel(&DAC_1_Handler, &DAC1_CH1, DAC_CHANNEL_1);
	
 // HAL_DACEx_SawtoothWaveGenerate(&DAC_1_Handler, DAC_CHANNEL_1, DAC_SAWTOOTH_POLARITY_DECREMENT, 2048,340);
  HAL_DACEx_SelfCalibrate(&DAC_1_Handler, &DAC1_CH1, DAC_CHANNEL_1);
	
	HAL_DAC_Start(&DAC_1_Handler,DAC_CHANNEL_1); //开启DAC通道1
	
//	HAL_DAC_SetValue(&DAC_1_Handler,DAC_CHANNEL_1,DAC_ALIGN_12B_R,2300);//12位右对齐数据格式设置DAC值
	//while(1);
}
void Set_compensate_slope(float Verror,float current_slope)
{
	static float comp_slope =0.0f;
	static uint16_t DAC_step=0x00;
	static uint16_t ST_MAX  =0x00;
	if(current_slope>1.0f)current_slope=1.0f;
	comp_slope=current_slope*0.5f;     //补偿电压斜率等于电感电流斜率的一半
	DAC_step=comp_slope*745.1565f;     //计算DAC寄存器步进值
	ST_MAX=Verror*1241.21212f;         //计算DAC寄存器最大值,(Verror*1000/3300)*4096
	/*修改寄存器*/
  MODIFY_REG(DAC1->STR1,DAC_STR1_STINCDATA1 | DAC_STR1_STRSTDATA1,(DAC_step << DAC_STR1_STINCDATA1_Pos)| (ST_MAX<< DAC_STR1_STRSTDATA1_Pos));
}

void change_adc(float v11)
{
	HAL_DAC_SetValue(&DAC_1_Handler,DAC_CHANNEL_1,DAC_ALIGN_12B_R,0);//12位右对齐数据格式设置DAC值

 // HAL_DAC_SetValue(&DAC_1_Handler,DAC_CHANNEL_1,DAC_ALIGN_12B_R,(v11*0.151515f)*4.96f*1000.0f+2048);//12位右对齐数据格式设置DAC值

}
