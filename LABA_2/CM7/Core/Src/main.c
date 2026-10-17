/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

QSPI_HandleTypeDef hqspi;

/* USER CODE BEGIN PV */
uint8_t dst[26];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_QUADSPI_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* dst объявлен как глобальная — здесь ничего не нужно */
  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
      Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
  __HAL_RCC_HSEM_CLK_ENABLE();
  HAL_HSEM_FastTake(HSEM_ID_0);
  HAL_HSEM_Release(HSEM_ID_0,0);
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
      Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_QUADSPI_Init();
  /* USER CODE BEGIN 2 */

  hqspi.ErrorCode = 0;
  if (Reset_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE) != NO_ERROR) {
      Error_Handler();
  }

  /* ===== ЭТАП 2: Reset Memory в QPI ===== */
  hqspi.ErrorCode = 0;
  if (Reset_Memory_cmd(&hqspi, MT25TL01G_QPI_MODE) != NO_ERROR) {
      Error_Handler();
  }
  HAL_Delay(200);   /* Flash возвращается в SPI-режим */

  /* ===== ЭТАП 3: Reset Enable в SPI ===== */
  hqspi.ErrorCode = 0;
  if (Reset_Enable_cmd(&hqspi, MT25TL01G_SPI_MODE) != NO_ERROR) {
      Error_Handler();
  }

  /* ===== ЭТАП 4: Reset Memory в SPI ===== */
  hqspi.ErrorCode = 0;
  if (Reset_Memory_cmd(&hqspi, MT25TL01G_SPI_MODE) != NO_ERROR) {
      Error_Handler();
  }
  HAL_Delay(200);

  /* ===== ЭТАП 5: Ожидание готовности ===== */
  hqspi.ErrorCode = 0;
  if (Wait_Flash_Ready(&hqspi, MT25TL01G_SPI_MODE) != NO_ERROR) {
      Error_Handler();
  }

  /* ===== ЭТАП 6: 4-byte Address Mode ===== */
  hqspi.ErrorCode = 0;
  if (Enter_4Byte_Address_Mode(&hqspi, MT25TL01G_SPI_MODE) != NO_ERROR) {
      Error_Handler();
  }

  /* ===== ЭТАП 7: Dummy Cycles через VCR ===== */
  hqspi.ErrorCode = 0;
  if (Configure_Dummy_Cycles(&hqspi, VCR_DUMMY_VALUE) != NO_ERROR) {
      Error_Handler();
  }

  /* ===== ЭТАП 8: Quad Enable ===== */
  hqspi.ErrorCode = 0;
  if (Configure_Quad_Enable(&hqspi) != NO_ERROR) {
      Error_Handler();
  }
  __NOP();

  /* ===== ЭТАП 9: Enter Quad I/O Mode ===== */
  hqspi.ErrorCode = 0;
  if (Enter_Quad_Mode(&hqspi) != NO_ERROR) {
      Error_Handler();
  }
  __NOP();

  /* ===== ЭТАП 10: Чтение 26 байт с 0x100000 ===== */
  hqspi.ErrorCode = 0;
  if (QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE,
                    0x100000, dst, 26,
                    DEFAULT_TIMEOUT) != NO_ERROR) {
      Error_Handler();
  }
  __NOP();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);
  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 6;
  hqspi.Init.FifoThreshold = 1;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;
  hqspi.Init.FlashSize = 26;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_ENABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */

  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */
/**
* @brief  Отправка команды Reset Enable
* @param  qspi - дескриптор QSPI
* @param  Mode - режим работы (QPI или SPI)
* @retval NO_ERROR или ERROR_CMD
*/
MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
   QSPI_CommandTypeDef command_send;

   /* �?нициализация структуры отправки команды */
   command_send.InstructionMode    = (Mode == MT25TL01G_QPI_MODE) ?
                                     QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
   command_send.Instruction        = RESET_ENABLE_CMD;
   command_send.AddressMode        = QSPI_ADDRESS_NONE;
   command_send.AlternateByteMode  = QSPI_ALTERNATE_BYTES_NONE;
   command_send.DataMode           = QSPI_DATA_NONE;
   command_send.DummyCycles        = 0;
   command_send.DdrMode            = QSPI_DDR_MODE_DISABLE;
   command_send.DdrHoldHalfCycle   = QSPI_DDR_HHC_ANALOG_DELAY;
   command_send.SIOOMode           = QSPI_SIOO_INST_EVERY_CMD;

   /* Отправка команды */
   if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
   {
       return ERROR_CMD;
   }

   return NO_ERROR;
}

/**
* @brief  Отправка команды Memory Reset (Reset Memory)
* @param  qspi - дескриптор QSPI
* @param  Mode - режим работы (QPI или SPI)
* @retval NO_ERROR или ERROR_CMD
*/
MT25TL01G_Error_t Reset_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
   QSPI_CommandTypeDef command_send;

   /* �?нициализация структуры отправки команды */
   command_send.InstructionMode    = (Mode == MT25TL01G_QPI_MODE) ?
                                     QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
   command_send.Instruction        = MEMORY_RESET_CMD;
   command_send.AddressMode        = QSPI_ADDRESS_NONE;
   command_send.AlternateByteMode  = QSPI_ALTERNATE_BYTES_NONE;
   command_send.DataMode           = QSPI_DATA_NONE;
   command_send.DummyCycles        = 0;
   command_send.DdrMode            = QSPI_DDR_MODE_DISABLE;
   command_send.DdrHoldHalfCycle   = QSPI_DDR_HHC_ANALOG_DELAY;
   command_send.SIOOMode           = QSPI_SIOO_INST_EVERY_CMD;

   /* Отправка команды */
   if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
   {
       return ERROR_CMD;
   }

   return NO_ERROR;
}

/**
* @brief  Ожидание готовности микросхемы (сброс бита WIP)
* @param  qspi - дескриптор QSPI
* @param  Mode - режим работы (QPI или SPI)
* @retval NO_ERROR или ERROR_AUTOPOLLING
*/
MT25TL01G_Error_t Wait_Flash_Ready(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
   QSPI_CommandTypeDef s_command;
   QSPI_AutoPollingTypeDef s_config;

   /* Настройка команды чтения регистра статуса */
   s_command.InstructionMode   = (Mode == MT25TL01G_QPI_MODE) ?
                                 QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = 0x05;  /* READ_STATUS_REG_CMD */
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = (Mode == MT25TL01G_QPI_MODE) ?
                                 QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Настройка автоматического опроса */
   s_config.Match              = 0;
   s_config.Mask               = 0x01;  /* Бит WIP (Write In Progress) */
   s_config.MatchMode          = QSPI_MATCH_MODE_AND;
   s_config.StatusBytesSize    = 1;
   s_config.Interval           = 0x10;
   s_config.AutomaticStop      = QSPI_AUTOMATIC_STOP_ENABLE;

   if (HAL_QSPI_AutoPolling(qspi, &s_command, &s_config, DEFAULT_TIMEOUT) != HAL_OK)
   {
       return ERROR_AUTOPOLLING;
   }

   return NO_ERROR;
}


/**
 * @brief  Переход в режим 4-байтной адресации
 */
MT25TL01G_Error_t Enter_4Byte_Address_Mode(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
    QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode    = (Mode == MT25TL01G_QPI_MODE) ?
                             QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction        = ENTER_4BYTE_ADDR_CMD;
    cmd.AddressMode        = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode  = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode           = QSPI_DATA_NONE;
    cmd.DummyCycles        = 0;
    cmd.DdrMode            = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle   = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode           = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;
    return NO_ERROR;
}

/**
 * @brief  Настройка Dummy-циклов через VCR
 */
MT25TL01G_Error_t Configure_Dummy_Cycles(QSPI_HandleTypeDef *qspi, uint8_t dummy_cycles_value)
{
    QSPI_CommandTypeDef cmd = {0};
    uint8_t reg_data;

    /* 1. Чтение VCR */
    cmd.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction       = READ_VCR_CMD;
    cmd.AddressMode       = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode          = QSPI_DATA_1_LINE;
    cmd.DummyCycles       = 0;
    cmd.DdrMode           = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;
    if (HAL_QSPI_Receive(qspi, &reg_data, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_RECEIVE;

    /* 2. �?зменяем поле Dummy */
    reg_data = (reg_data & 0x0F) | (dummy_cycles_value << 4);

    /* 3. Write Enable */
    cmd.Instruction = WRITE_ENABLE_CMD;
    cmd.DataMode    = QSPI_DATA_NONE;
    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;

    /* 4. Write VCR */
    cmd.Instruction = WRITE_VCR_CMD;
    cmd.DataMode    = QSPI_DATA_1_LINE;
    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;
    if (HAL_QSPI_Transmit(qspi, &reg_data, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_TRANSMIT;

    /* 5. Ожидание готовности */
    return Wait_Flash_Ready(qspi, MT25TL01G_SPI_MODE);
}

/**
 * @brief  Настройка Enhanced Volatile Config Register (Quad Enable)
 */
MT25TL01G_Error_t Configure_Quad_Enable(QSPI_HandleTypeDef *qspi)
{
    QSPI_CommandTypeDef cmd = {0};
    uint8_t value = 0x7F;

    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction     = WRITE_ENABLE_CMD;
    cmd.AddressMode     = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode        = QSPI_DATA_NONE;
    cmd.DummyCycles     = 0;
    cmd.DdrMode         = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode        = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;

    cmd.Instruction = WRITE_EVCR_CMD;
    cmd.DataMode    = QSPI_DATA_1_LINE;
    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;
    if (HAL_QSPI_Transmit(qspi, &value, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_TRANSMIT;

    return NO_ERROR;
}

/**
 * @brief  Переход в режим Quad I/O
 */
MT25TL01G_Error_t Enter_Quad_Mode(QSPI_HandleTypeDef *qspi)
{
    QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode    = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction        = ENTER_QUAD_CMD;
    cmd.AddressMode        = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode  = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode           = QSPI_DATA_NONE;
    cmd.DummyCycles        = 0;
    cmd.DdrMode            = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle   = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode           = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &cmd, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;
    return NO_ERROR;
}

/**
 * @brief  Quad I/O DTR Fast Read
 */
MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode,
                                 uint32_t Address, uint8_t* data_p,
                                 uint32_t data_size, uint32_t Timeout)
{
    QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode    = (Mode == MT25TL01G_QPI_MODE) ?
                             QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction        = QUAD_IO_DTR_FAST_READ;
    cmd.AddressMode        = (Mode == MT25TL01G_QPI_MODE) ?
                             QSPI_ADDRESS_4_LINES : QSPI_ADDRESS_1_LINE;
    cmd.AddressSize        = QSPI_ADDRESS_32_BITS;
    cmd.Address            = Address;
    cmd.AlternateByteMode  = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode           = (Mode == MT25TL01G_QPI_MODE) ?
                             QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
    cmd.DummyCycles        = DTR_DUMMY_CYCLES;
    cmd.DdrMode            = QSPI_DDR_MODE_ENABLE;
    cmd.DdrHoldHalfCycle   = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode           = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(hqspi, &cmd, Timeout) != HAL_OK)
        return ERROR_CMD;
    if (HAL_QSPI_Receive(hqspi, data_p, Timeout) != HAL_OK)
        return ERROR_RECEIVE;

    return NO_ERROR;
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
