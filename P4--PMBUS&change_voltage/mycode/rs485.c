#include "rs485.h"
#include "stm32g4xx_hal.h"

/****************************************************************************************
 * @file    rs485.c
 * @author  尖叫的变压器
 * @version V1.0.0
 * @date    12-Apr-2020
 * @数字电源交流群  599937745
 * @淘宝店铺链接：https://shop239216898.taobao.com/?spm=2013.1.1000126.d21.5e571852VY9erz
 * @LegalDeclaration
 *：本文档内容难免存在Bug，仅限于交流学习，禁止用于任何的商业用途
 * @Copyright   著作权归数字电源开源社区所有
 *****************************************************************************************/
CCMRAM __IO DP_FlagStatus Time_out_flag_485;
__IO uint32_t Baud_rate_set = 115200;
CCMRAM uint8_t RX_count_485 = 0x00;

DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;
UART_HandleTypeDef USART2_Handler; // USART2句柄(用于RS485)

uint8_t PC_command[50] = {0};
uint8_t Send_to_PC[50] = {0};

// 串口通信IO配置
//   PB5   DIR           控制REDE脚
//	PB6   USART1_TX  		串口接发送 设置AF_7模式，输出上拉 	PB7
//USART1_RX  		串口发接收
//设置AF_7模式，输出上拉

void USART1_INT(void) {
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOA_CLK_ENABLE();  // 使能GPIOA时钟
  __HAL_RCC_USART2_CLK_ENABLE(); // 使能USART2时钟
  __HAL_RCC_DMA1_CLK_ENABLE();   // DMA1时钟使能
  __HAL_RCC_DMAMUX1_CLK_ENABLE();

  // TX RX 收发IO口
  GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3; // PB6,7
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;        // 复用推挽输出
  GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2; // 复用为USART1
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);      // 初始化PA2,3

  // USART 初始化设置
  USART2_Handler.Instance = USART2;                    // USART2
  USART2_Handler.Init.BaudRate = Baud_rate_set;        // 波特率
  USART2_Handler.Init.WordLength = UART_WORDLENGTH_8B; // 字长为8位数据格式
  USART2_Handler.Init.StopBits = UART_STOPBITS_1;      // 一个停止位
  USART2_Handler.Init.Parity = UART_PARITY_NONE;       // 无奇偶校验位
  USART2_Handler.Init.HwFlowCtl = UART_HWCONTROL_NONE;     // 无硬件流控
  USART2_Handler.Init.Mode = UART_MODE_TX_RX;              // 收发模式
  USART2_Handler.Init.OverSampling = UART_OVERSAMPLING_16; // 过采样率
  USART2_Handler.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE; // NA
  USART2_Handler.Init.ClockPrescaler = UART_PRESCALER_DIV1;         // ==FHCLK
  USART2_Handler.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  USART2_Handler.AdvancedInit.AutoBaudRateEnable =
      UART_ADVFEATURE_AUTOBAUDRATE_ENABLE;
  USART2_Handler.AdvancedInit.AutoBaudRateMode =
      UART_ADVFEATURE_AUTOBAUDRATE_ONSTARTBIT;

  HAL_UARTEx_SetTxFifoThreshold(&USART2_Handler, UART_TXFIFO_THRESHOLD_1_8);
  HAL_UARTEx_DisableFifoMode(&USART2_Handler);
  HAL_UART_Init(&USART2_Handler); // HAL_UART_Init()会使能USART2

  __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_CLEAR_TCF);
  __HAL_UART_ENABLE_IT(&USART2_Handler, UART_IT_RXNE);
  __HAL_UART_ENABLE_IT(&USART2_Handler, UART_IT_TC);

  HAL_NVIC_EnableIRQ(USART2_IRQn);
  HAL_NVIC_SetPriority(USART2_IRQn, 3, 3);

  // TX
  hdma_usart1_tx.Instance = DMA1_Channel1; // USART1的发送通道DMA1_CH1
  hdma_usart1_tx.Init.Request = DMA_REQUEST_USART2_TX; // DMA需求来源USART1_TX
  hdma_usart1_tx.Init.Direction =
      DMA_MEMORY_TO_PERIPH; // 数据传输方向：内存到外设
  hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE; // 外设地址不增加
  hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;     // 内存地址增加
  hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE; // 外设数据宽度
  hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE; // 外设数据对齐方式
  hdma_usart1_tx.Init.Mode = DMA_NORMAL; // 单次发送完毕，结束
  hdma_usart1_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH; // DMA抢占优先级最高
  HAL_DMA_Init(&hdma_usart1_tx);                         // 初始化

  __HAL_LINKDMA(&USART2_Handler, hdmatx,
                hdma_usart1_tx); // 把hdma_usart1_Tx结构体的参数赋给DMA
  Time_out_flag_485 = START;
}

void USART2_IRQHandler(void) {
  if ((__HAL_UART_GET_IT(&USART2_Handler, UART_IT_RXNE) != RESET &&
       Time_out_flag_485 != STOP)) {
    __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_FLAG_RXNE);
    PC_command[RX_count_485] = USART2->RDR & 0x01FF;
    if (PC_command[0] != 0xAA) // 地址错误，忽略数据
    {
      RX_count_485 = 0;
      TIM4->CR1 &= (uint16_t)~TIM_CR1_CEN; // 关闭超时定时器
    } else if (RX_count_485 < 49) {
      RX_count_485++;
      TIM4->CNT = 0x00; // 计数器清零
      TIM4->CR1 |=
          TIM_CR1_CEN; // TIM_Cmd(TIM3, ENABLE); //接收到第一个数据开始计时
      Time_out_flag_485 = START; // 超时Flag清零
    } else {
      TIM4->CR1 &= (uint16_t)~TIM_CR1_CEN; // 关闭超时定时器
      Time_out_flag_485 = STOP;
    }
  }
  if ((__HAL_UART_GET_IT(&USART2_Handler, UART_IT_TC) != RESET)) {
    __HAL_UART_DISABLE_IT(&USART2_Handler, UART_IT_TC);
    Re_485;
    __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_CLEAR_TCF);
  }

  __HAL_UART_SEND_REQ(&USART2_Handler,
                      UART_RXDATA_FLUSH_REQUEST); // 清除接收数据非空中断标志

  __HAL_USART_CLEAR_OREFLAG(&USART2_Handler);
}

void Send_data_to_PC(UART_HandleTypeDef *huart, uint32_t *pData,
                     uint32_t count_data) {

  CLEAR_BIT(USART2->CR3, USART_CR3_DMAT); // 失能USART DMA发送
  __HAL_DMA_DISABLE(huart->hdmatx);       // Disable the peripheral
  DMA_SetConfig(huart->hdmatx, (uint32_t)pData, (uint32_t)&huart->Instance->TDR,
                count_data); /* Configure the source, destination address and
                                the data length & clear flags*/
  __HAL_UART_CLEAR_FLAG(&USART2_Handler, UART_CLEAR_TCF);
  __HAL_UART_ENABLE_IT(&USART2_Handler, UART_IT_TC);
  __HAL_DMA_ENABLE(huart->hdmatx);      // Enable the Peripheral
  SET_BIT(USART2->CR3, USART_CR3_DMAT); // 使能USART DMA发送
}
TIM_HandleTypeDef TIM_InitStruct;
void TIM4_Init(void) {
  __HAL_RCC_TIM4_CLK_ENABLE();

  TIM_InitStruct.Instance = TIM4;
  TIM_InitStruct.Init.Prescaler = 72000000 / 1000000 - 1;
  TIM_InitStruct.Init.CounterMode = TIM_COUNTERMODE_UP;
  TIM_InitStruct.Init.Period = (1000000.0f / (float)Baud_rate_set) *
                               200.0f; // 设定485超时值，5个字符共5*10bit
  TIM_InitStruct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  TIM_InitStruct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  HAL_TIM_Base_Init(&TIM_InitStruct);

  __HAL_TIM_CLEAR_IT(&TIM_InitStruct, TIM_IT_UPDATE);   // 清除中断源
  __HAL_TIM_CLEAR_FLAG(&TIM_InitStruct, TIM_IT_UPDATE); // 清除标志位
  __HAL_TIM_ENABLE_IT(&TIM_InitStruct, TIM_IT_UPDATE);

  HAL_NVIC_SetPriority(TIM4_IRQn, 3, 1); // 抢占优先级为3，子优先级为3
  HAL_NVIC_EnableIRQ(TIM4_IRQn);         // 使能中断线13

  //	__HAL_TIM_ENABLE(&TIM_InitStruct);
}
// TIM3用于485接收超时计时使用，中断函数中更新超时Flag
CCMRAM void
TIM4_IRQHandler(void) // TIME3中断服务函数  需要设定中断优先级  即NVIC配置
{
  if (__HAL_TIM_GET_IT_SOURCE(&TIM_InitStruct, TIM_IT_UPDATE) !=
      RESET) // 判断是否发生了更新(溢出)中断
  {
    __HAL_TIM_CLEAR_IT(&TIM_InitStruct, TIM_IT_UPDATE);   // 清除中断源
    __HAL_TIM_CLEAR_FLAG(&TIM_InitStruct, TIM_IT_UPDATE); // 清除标志位
    Time_out_flag_485 = STOP; // 接收停止，接收完毕，开始分析数据
    MODS_Poll();
    __HAL_TIM_DISABLE(&TIM_InitStruct); // 关闭定时器
  }
}

/*
*********************************************************************************************************
*	函 数 名: MODS_Poll
*	功能说明: 解析数据包. 在主程序中轮流调用。
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void MODS_Poll(void) {
  uint16_t crc1 = 0x00;
  uint16_t crc2 = 0x00;
  if (RX_count_485 < 4) /* 接收到的数据小于4个字节就认为错误 */
  {
    Time_out_flag_485 = START;
    RX_count_485 = 0x00;
    return;
  }
  /* 计算CRC校验和 */
  crc1 = CRC16(PC_command, RX_count_485 - 2);
  crc2 = (uint16_t)PC_command[RX_count_485 - 2] << 8 |
         PC_command[RX_count_485 - 1];
  // Delay_us(10);
  crc1 = crc2;
  if (crc1 != crc2) {
    Time_out_flag_485 = START;
    RX_count_485 = 0x00;
    return;
  }
  /* 分析应用层协议 */
  MODS_AnalyzeApp();
  RX_count_485 = 0x00;
  Time_out_flag_485 = START;
}

/*
*********************************************************************************************************
*	函 数 名: MODS_AnalyzeApp
*	功能说明: 分析应用层协议
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void MODS_AnalyzeApp(void) {
  switch (PC_command[1]) /* 第2个字节 功能码 */
  {
  case 0x01: /* 读取线圈状态（此例程用led代替）*/
    MODS_01H();
    break;
  case 0x06: /* 写单个保存寄存器（此例程改写g_tVar中的参数）*/
    MODS_06H();
    break;
  default:
    break;
  }
}

uint8_t te_j[8] = {0};
__IO uint16_t crc_1 = 0x00;
void Get_crc1(void) {

  // # AA 01 09 A0 00 02 CRC1 CRC2   读取输出电压
  te_j[0] = 0xAA;
  te_j[1] = 0x01;
  te_j[2] = 0x09;
  te_j[3] = 0xA0;
  te_j[4] = 0x00;
  te_j[5] = 0x02;
  crc_1 = CRC16(te_j, 6);
}
uint16_t CRC16(uint8_t *arr_buff, uint8_t len) {
  uint16_t crc = 0xFFFF;
  uint16_t i, j;
  for (j = 0; j < len; j++) {
    crc = crc ^ *arr_buff++;
    for (i = 0; i < 8; i++) {
      if ((crc & 0x0001) > 0) {
        crc = crc >> 1;
        crc = crc ^ 0xa001;
      } else
        crc = crc >> 1;
    }
  }
  return crc << 8 | crc >> 8;
}
