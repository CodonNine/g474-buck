/****************************************************************************************
  * @file    state_machine.c
  * @author  尖叫的变压器
  * @version V1.0.0
  * @date    12-Apr-2020
	* @数字电源交流群  599937745
  * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
  * @LegalDeclaration ：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
	* @Copyright   著作权归数字电源开源社区所有
*****************************************************************************************/

#include "state_machine.h"
/**********************定义变量**********************************/
CCMRAM __IO uint16_t   Vin             =0;
CCMRAM __IO uint16_t   Vout            =0;
CCMRAM __IO uint16_t   Iout            =0;
CCMRAM __IO uint16_t   Target_voltage  =5000;

CCMRAM __IO uint16_t   Target_voltage_ov  =14300;
CCMRAM __IO uint16_t   Target_current_oc  =5500;

extern   uint8_t    PC_command[50];

/**********************调试使用**********************************/
CCMRAM __IO float      Vin_f           =0;  //输入电压
CCMRAM __IO float      Vout_f          =0;  //输出电压
CCMRAM __IO float      Vout1_f         =0;  //输出电压
CCMRAM __IO float      Iout_f          =0;  //输出电流
/**********************定义标志为*********************************/
CCMRAM DP_FlagStatus    flag_Soft_start =START;
CCMRAM DP_FlagStatus    flag_start_cnt  =START;
CCMRAM DP_FlagStatus    ERROR_flag      =STOP;
CCMRAM DP_FlagStatus    Data_update_flag=STOP;
CCMRAM __IO uint8_t     i               =0;
CCMRAM __IO uint8_t     j               =0;
CCMRAM __IO uint8_t     k               =0;
/**********************外部变量**************************************/   
extern __IO uint16_t  ADC2_RESULT[3]; 
/********************************************************************/
//外部定义结构体：
extern DMA_HandleTypeDef  ADC2_DMA_Handler;

/**********************调频参数定义**************************************/
__IO float trig_frequency=20000.0f;  //频率从最小变化到最大然后递减到最小
__IO float Fmax_pwm=210000.0f;       //最大开关频率
__IO float Fmin_pwm=190000.0f;       //最小开关频率
__IO float Period_max=0.0f;          //最大PWM周期
__IO float Period_min=0.0f;          //最小PWM周期
__IO float Period_step=0.0f;         //周期步进
__IO uint32_t odd=0x00;              //偶数频率判断
extern __IO float BUCK_PWM_PERIOD;   //外部定义的PWM周期


/**********************复位变量**************************************/
CCMRAM void Reset_VAR(void)
{
	
	flag_Soft_start =START;
	flag_start_cnt  =START;
	
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = 100;  //更新HRTIM1中（比较寄存器的值）
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP3xR = 50;  
 
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP1xR = 100;
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP3xR = 50;
	HRTIM1->sCommonRegs.OENR |= HRTIM_OUTPUT_TB2;
	
  Vin             =0;
  Vout            =0;
  Iout            =0;

  Target_voltage  =5000;
  Target_voltage_ov  =7500;
  Target_current_oc  =7500;
/**********************调试使用**********************************/
	Vin_f           =0;  //输入电压
	Vout_f          =0;  //输出电压
	Iout_f          =0;  //输出电流
	
  flag_Soft_start =START;
  flag_start_cnt  =START;
	ERROR_flag      =STOP;
	i=0;j=0;k=0;
	ADC2_RESULT[0]=0x00;
	ADC2_RESULT[1]=0x00;
	ADC2_RESULT[2]=0x00;
	
	Period_max=((1000000.0f/Fmin_pwm)*1000.0f)/0.183f;
  Period_min=((1000000.0f/Fmax_pwm)*1000.0f)/0.183f;
	Period_step=2*(Period_max-Period_min)/((1000000.0f/trig_frequency)/5.0f);
	
}

/**********************系统任务**************************************/
typedef enum
{
 Task_0_Initial_state, //初始状态
 Task_1_Get_ADC_VALUE, //获取ADC值
 Task_2_Vin_detc,      //检测输入电压
 Task_3_Iout_detc,     //检测输出电压
 Task_4_Soft_start     //开始缓启动
}System_Task;

CCMRAM System_Task Current_State,Next_State; 

CCMRAM void bcfsm(void)  //CCMRAM把函数放进CCRAM内存，加速执行速度
{
	Next_State=Current_State=Task_0_Initial_state;
	type_3_tustin();
	while(1)
	{	 
		 Current_State=Next_State;
		 switch(Current_State)
			{
				case Task_0_Initial_state:
													{	 
                             Reset_VAR();												 //复位变量
														 type_3_int();                       //Type3补偿器初始化
														 Delay_ms(500);                      //等待电压电流归零													  									                      													
														 Next_State=Task_1_Get_ADC_VALUE;		 //下一状态：读取ADC值										
													}  
													break;
				 case Task_1_Get_ADC_VALUE ://获取ADC电压
													{			

													//ADC1_RESULT[1]保存输出电流
													//ADC1_RESULT[2]保存输入电压														
															if(Data_update_flag==START)	       //检测到ADC数据有更新													
															{																	
															  Iout=ADC2_RESULT[1];
																Vin=ADC2_RESULT[2];
																Next_State=Task_2_Vin_detc;
																Data_update_flag=STOP;
                                if(ERROR_flag==START)Next_State=Task_0_Initial_state;														
															}	
															else  Next_State=Task_1_Get_ADC_VALUE;  //等待数据更新
													}
													break;
				case Task_2_Vin_detc://检测输入电压
													{			
                              Vin_f=(float)((Vin*3300)>>12)*0.0175f;  //((Vin*3300)>>12)*17.5/1000 ，17.5代表电阻分压，1000转化为V														
															if(Vin_f>36.0f||Vin_f<12.0f)				    
																{
																	Red_ON();
																	ERROR_flag=START;
																	Next_State=Task_0_Initial_state;    //下一状态：复位
																	break;
																}
														  Next_State=Task_3_Iout_detc;					 	//低压正常，开始检测输出		
													}																								
												break;
				case Task_3_Iout_detc : //检测输入电流 
													{			
                              Iout_f=(float)((Iout*3300)>>12)*0.0019047f;//((Vin*3300)/4096)/17.5/30;//17.5代表放大倍数，30代表采样电阻值
														  
														 if(Iout_f>3.0f)
															{
																 Red_ON();
																 ERROR_flag=START;
																 Next_State=Task_0_Initial_state;//输出电压大于14V，触发输出过压保护	
																 break;
															}
														if(flag_start_cnt!=STOP)	Next_State=Task_4_Soft_start ; 
                            else 		Next_State=Task_1_Get_ADC_VALUE;																																																																	 												
													}					
													break;						
				case Task_4_Soft_start ://缓启动
													{
															flag_start_cnt=STOP;
                              /*Add your code here!
                              */
                              Green_ON();//系统指示													
													  	Next_State=Task_1_Get_ADC_VALUE;													
													}														
													break;													
				default:          break;
			}
	}
}
  
//ADC2_RESULT[0]保存输出电压
//ADC2_RESULT[1]保存输出电流
//ADC2_RESULT[2]保存输入电压
uint8_t dir_fre=0x00;
CCMRAM void HRTIM1_TIMA_IRQHandler(void)
{
static uint16_t V_temp=0x00;
static uint16_t V_temp_1=0x00;
static uint16_t Vn=0x00,Vn_1=0x00,Vn_2=0x00,Vn_3;

if((HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].TIMxDIER & HRTIM_TIM_IT_REP) == HRTIM_TIM_IT_REP)
{
 HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].TIMxICR = HRTIM_TIM_IT_REP;
 if(__HAL_DMA_GET_FLAG(&ADC2_DMA_Handler, DMA_FLAG_TC3)!=RESET)__HAL_DMA_CLEAR_FLAG(&ADC2_DMA_Handler, DMA_FLAG_TC3);	
 Data_update_flag=START;	
 
 Vn=(Vn_1+Vn_2+Vn_3+ADC2_RESULT[0])>>2;Vn_1=Vn_2;Vn_2=Vn_3;Vn_3=ADC2_RESULT[0];
 Vout_f    =(float)((Vn*3277)>>12)*0.0175f;	Vout   =Vout_f*1000.0f;
 
 if(Vout>Target_voltage_ov||(ERROR_flag==START))
 {
	HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = 100;  //更新HRTIM1中（比较寄存器的值）
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP3xR = 50;  
	ERROR_flag=START;Red_ON();
	return;
 }
 
/********************************************************************************************************/ 
 //更新PWM周期，在最大频率和最小频率之间来回波动
 		//odd
	 if(dir_fre==0x00)BUCK_PWM_PERIOD=BUCK_PWM_PERIOD-Period_step;
	 else             BUCK_PWM_PERIOD=BUCK_PWM_PERIOD+Period_step; 
			
	 if(BUCK_PWM_PERIOD<Period_min)dir_fre=0x01;
	 if(BUCK_PWM_PERIOD>Period_max)dir_fre=0x00; //190~210
		

	 HRTIM1->sMasterRegs.MPER =BUCK_PWM_PERIOD;
	 HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].PERxR = BUCK_PWM_PERIOD;
	 
/********************************************************************************************************/ 	 
   V_temp=Vout;
	if(flag_start_cnt==STOP)
	 {
		type_3_cal(V_temp,V_temp_1);
		if(flag_Soft_start!=STOP)
		 {		
			 if(V_temp_1>Target_voltage){flag_Soft_start=STOP;}
			 else  V_temp_1+=5;		   	 
		 }
	 }
	}
}






