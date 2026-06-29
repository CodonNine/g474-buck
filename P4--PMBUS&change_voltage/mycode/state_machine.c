/****************************************************************************************
 * @file    state_machine.c
 * @author  尖叫的变压器
 * @version V1.0.0
 * @date    12-Apr-2020
 * @数字电源交流群  599937745
 * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
 * @LegalDeclaration
 *：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
 * @Copyright   著作权归数字电源开源社区所有
 *****************************************************************************************/

#include "state_machine.h"
/**********************定义变量**********************************/
CCMRAM __IO uint16_t Vin = 0;
CCMRAM __IO uint16_t Vout = 0;
CCMRAM __IO uint16_t Iout = 0;
CCMRAM __IO uint16_t Target_voltage = 0;
CCMRAM __IO uint16_t Target_current = 0;
CCMRAM __IO uint16_t V_temp_1 = 0x00;

CCMRAM __IO uint16_t Target_voltage_ov = 0;
CCMRAM __IO uint16_t Target_current_oc = 0;

extern UART_HandleTypeDef USART2_Handler; // USART2句柄(用于RS485)
extern uint8_t PC_command[50];
extern uint8_t Send_to_PC[50];
extern DP_FlagStatus Time_out_flag_485;

/**********************调试使用**********************************/
CCMRAM __IO float Vin_f = 0;   // 输入电压
CCMRAM __IO float Vout_f = 0;  // 输出电压
CCMRAM __IO float Vout1_f = 0; // 输出电压
CCMRAM __IO float Iout_f = 0;  // 输出电流
/**********************定义标志为*********************************/
CCMRAM DP_FlagStatus flag_Soft_start = START;
CCMRAM DP_FlagStatus flag_start_cnt = START;
CCMRAM DP_FlagStatus ERROR_flag = STOP;
CCMRAM DP_FlagStatus Data_update_flag = STOP;
CCMRAM __IO uint8_t i = 0;
CCMRAM __IO uint8_t j = 0;
CCMRAM __IO uint8_t k = 0;
/**********************外部变量**************************************/
extern __IO uint16_t ADC2_RESULT[3];
/********************************************************************/
// 外部定义结构体：
extern DMA_HandleTypeDef ADC2_DMA_Handler;

/**********************复位变量**************************************/
CCMRAM void Reset_VAR(void) {

  flag_Soft_start = START;
  flag_start_cnt = START;

  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR =
      100; // 更新HRTIM1中（比较寄存器的值）
  HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP3xR = 50;

  Vin = 0;
  Vout = 0;
  Iout = 0;

  Target_voltage = 5000;
  Target_current = 1000;
  V_temp_1 = 0;
  Target_voltage_ov = 8000;
  Target_current_oc = 4000;
  /**********************调试使用**********************************/
  Vin_f = 0;  // 输入电压
  Vout_f = 0; // 输出电压
  Iout_f = 0; // 输出电流

  flag_Soft_start = START;
  flag_start_cnt = START;
  ERROR_flag = STOP;
  i = 0;
  j = 0;
  k = 0;
  ADC2_RESULT[0] = 0x00;
  ADC2_RESULT[1] = 0x00;
  ADC2_RESULT[2] = 0x00;
}

/**********************系统任务**************************************/
typedef enum {
  Task_0_Initial_state, // 初始状态
  Task_1_Get_ADC_VALUE, // 获取ADC值
  Task_2_Vin_detc,      // 检测输入电压
  Task_3_PC_command,    // 检测输出电压
  Task_4_Soft_start     // 开始缓启动
} System_Task;

CCMRAM System_Task Current_State, Next_State;

CCMRAM void bcfsm(void) // CCMRAM把函数放进CCRAM内存，加速执行速度
{
  Next_State = Current_State = Task_0_Initial_state;
  while (1) {
    Current_State = Next_State;
    switch (Current_State) {
    case Task_0_Initial_state: {
      Reset_VAR();                       // 复位变量
      PID_INT();                         // 初始化补偿器
      Delay_ms(500);                     // 等待电压电流归零
      Next_State = Task_1_Get_ADC_VALUE; // 下一状态：读取ADC值
    } break;
    case Task_1_Get_ADC_VALUE: // 获取ADC电压
    {

      // ADC1_RESULT[1]保存输出电流
      // ADC1_RESULT[2]保存输入电压
      if (Data_update_flag == START) // 检测到ADC数据有更新
      {
        Vin = ADC2_RESULT[2];
        Next_State = Task_2_Vin_detc;
        Data_update_flag = STOP;
        if (ERROR_flag == START)
          Next_State = Task_0_Initial_state;
      } else
        Next_State = Task_1_Get_ADC_VALUE; // 等待数据更新
    } break;
    case Task_2_Vin_detc: // 检测输入电压
    {
      Vin_f =
          (float)((Vin * 3300) >> 12) *
          0.0175f; //((Vin*3300)>>12)*17.5/1000 ，17.5代表电阻分压，1000转化为V
      if (Vin_f > 36.0f || Vin_f < 12.0f) {
        Red_ON();
        ERROR_flag = START;
        Next_State = Task_0_Initial_state; // 下一状态：复位
        break;
      }
      Next_State = Task_3_PC_command; // 低压正常，开始检测输出
    } break;
    case Task_3_PC_command: // 检测输出电流
    {
      if (Time_out_flag_485 == STOP) {
        MODS_Poll();
      } // 发送完成标志为清零
      if (flag_start_cnt != STOP)
        Next_State = Task_4_Soft_start;
      else
        Next_State = Task_1_Get_ADC_VALUE;
    } break;
    case Task_4_Soft_start: // 缓启动
    {
      flag_start_cnt = STOP;
      /*Add your code here!
       */
      Green_ON(); // 系统指示
      Next_State = Task_1_Get_ADC_VALUE;
    } break;
    default:
      break;
    }
  }
}

// ADC2_RESULT[0]保存输出电压
// ADC2_RESULT[1]保存输出电流
// ADC2_RESULT[2]保存输入电压
CCMRAM void HRTIM1_TIMA_IRQHandler(void) {
  ////50V/V，采样电阻2毫欧，100mV/A,偏置电压1650V，-0.3A对应，1650-(100mV/A)*0.3A=1620mV,(1620/3300)*4096=2010
  static uint16_t V_temp = 0x00;

  static uint16_t Vn = 0x00, Vn_1 = 0x00, Vn_2 = 0x00, Vn_3;
  static uint16_t In = 0x00, In_1 = 0x00, In_2 = 0x00, In_3;

  if ((HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].TIMxDIER &
       HRTIM_TIM_IT_REP) == HRTIM_TIM_IT_REP) {
    HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].TIMxICR = HRTIM_TIM_IT_REP;
    if (__HAL_DMA_GET_FLAG(&ADC2_DMA_Handler, DMA_FLAG_TC3) != RESET)
      __HAL_DMA_CLEAR_FLAG(&ADC2_DMA_Handler, DMA_FLAG_TC3);
    Data_update_flag = START;

    Vn = (Vn_1 + Vn_2 + Vn_3 + ADC2_RESULT[0]) >> 2;
    Vn_1 = Vn_2;
    Vn_2 = Vn_3;
    Vn_3 = ADC2_RESULT[0];
    Vout_f = ((float)((Vn * 3300) >> 12) * 0.0175f + 0.0892f) * 0.9357163f;
    Vout = Vout_f * 1000.0f;

    In = (In_1 + In_2 + In_3 + ADC2_RESULT[1]) >> 2;
    In_1 = In_2;
    In_2 = In_3;
    In_3 = ADC2_RESULT[1];
    Iout_f = (float)((In * 3300) >> 12) * 0.0019047f;
    Iout = Iout_f * 1000.0f; //-T_delta_cs

    if (Vout > Target_voltage_ov || Iout > Target_current_oc ||
        (ERROR_flag == START)) {
      HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR =
          100; // 更新HRTIM1中（比较寄存器的值）
      HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP3xR = 50;
      ERROR_flag = START;
      Red_ON();
      return;
    }
    V_temp = Vout;
    if (flag_start_cnt == STOP) {
      PID_Incremental(V_temp, Iout, V_temp_1, Target_current);
      if (flag_Soft_start != STOP) {
        if (V_temp_1 > Target_voltage) {
          flag_Soft_start = STOP;
        } else
          V_temp_1 += 5;
      }
    }
  }
}

CCMRAM void MODS_01H(void) {
  uint16_t Register_power_board = 0x00;
  uint16_t crc_send_data = 0x00;
  Register_power_board = (uint16_t)PC_command[2] << 8 | PC_command[3];
  Send_to_PC[0] = 0xAA; // 地址
  Send_to_PC[1] = 0x01; // 功能吗
  Send_to_PC[2] = 0x02; // 字节数
  switch (Register_power_board) {
  case Reg_vout:
    Send_to_PC[3] = Vout >> 8;
    Send_to_PC[4] = Vout;
    break;
  case Reg_iout:
    Send_to_PC[3] = Iout >> 8;
    Send_to_PC[4] = Iout;
    break;
  default:
    Send_to_PC[3] = 0x00;
    Send_to_PC[4] = 0x00;
    break;
  }
  crc_send_data = CRC16(Send_to_PC, 5);
  Send_to_PC[5] = crc_send_data >> 8;
  Send_to_PC[6] = crc_send_data;
  Send_data_to_PC(&USART2_Handler, (uint32_t *)Send_to_PC, 7);
}

CCMRAM void MODS_06H(void) {
  uint16_t Register_power_board = 0x00;
  uint16_t crc_send_data = 0x00;
  uint16_t temp_var = 0x00;
  Send_to_PC[0] = 0xAA;          // 地址
  Send_to_PC[1] = PC_command[1]; // 功能吗
  Send_to_PC[2] = PC_command[2]; // 寄存器地址
  Send_to_PC[3] = PC_command[3];
  Register_power_board = (uint16_t)PC_command[2] << 8 | PC_command[3];
  temp_var = (uint16_t)PC_command[4] << 8 | PC_command[5];
  switch (Register_power_board) {
  case Reg_vset:
    if (temp_var > 12000)
      temp_var = 12000;
    if (temp_var <= 3300)
      temp_var = 3300; // 设定电压必须小于24.0V
    Target_voltage_ov = temp_var + 2000;
    V_temp_1 = temp_var;
    break;
  case Reg_Iset:
    if (temp_var > 5000)
      temp_var = 5000;
    if (temp_var <= 200)
      temp_var = 200; // 设定电流必须小于5.0A
    Target_current_oc = temp_var + 2000;
    Target_current = temp_var;
    break;
  default:
    break;
  }
  Send_to_PC[4] = 0x00; // 字节数
  Send_to_PC[5] = 0x01;

  crc_send_data = CRC16(Send_to_PC, 6);
  Send_to_PC[6] = crc_send_data >> 8;
  Send_to_PC[7] = crc_send_data;
  Send_data_to_PC(&USART2_Handler, (uint32_t *)Send_to_PC, 8);
}
