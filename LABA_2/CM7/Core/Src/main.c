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
int error_check;
uint16_t VCR;
uint8_t dst[1024];
uint8_t src[1024];
uint8_t dst2[1024];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_QUADSPI_Init(void);
/* USER CODE BEGIN PFP */
MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Memory_Reset_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Is_Ready_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Enter_4Bytes_Address_Mode_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Read_Volatile_Configuration_Register_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t *data);
MT25TL01G_Error_t Write_Volatile_Configuration_Register_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Write_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Enter_Quad_Input_Output_Mode_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_EraseSector(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address);
MT25TL01G_Error_t QSPI_Write_MultiPage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout );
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

		for (int i = 0; i < 1024; i++) {
			src[i] = i % 256;
		}

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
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
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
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

  // Инициализация
  error_check = Reset_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE);
  error_check = Memory_Reset_cmd(&hqspi, MT25TL01G_QPI_MODE);
  HAL_Delay(200);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_SPI_MODE);
  error_check = Enter_4Bytes_Address_Mode_cmd(&hqspi, MT25TL01G_SPI_MODE);
  error_check = Read_Volatile_Configuration_Register_cmd(&hqspi, MT25TL01G_SPI_MODE, &VCR);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_SPI_MODE);
  error_check = Write_Enable_cmd(&hqspi, MT25TL01G_SPI_MODE);
  VCR = 0x3B3B;
  error_check = Write_Volatile_Configuration_Register_cmd(&hqspi, MT25TL01G_SPI_MODE);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_SPI_MODE);
  error_check = Enter_Quad_Input_Output_Mode_cmd(&hqspi, MT25TL01G_SPI_MODE);

  // Очистка сектора памяти
  error_check = Write_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE);
  error_check = QSPI_EraseSector(&hqspi, MT25TL01G_QPI_MODE, 0x100000);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_QPI_MODE);

  // Чтение массива dst
  error_check = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst, 1024, DEFAULT_TIMEOUT);

  // Запись src
  error_check = Write_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_QPI_MODE);
  error_check = QSPI_Write_MultiPage(&hqspi, MT25TL01G_QPI_MODE, 0x100000, src, 1024, DEFAULT_TIMEOUT);
  error_check = Is_Ready_cmd(&hqspi, MT25TL01G_QPI_MODE);

  // Чтение данных
  error_check = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst2, 1024, DEFAULT_TIMEOUT);

  __NOP();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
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
// hqspi.Init.FlashSize = 26; hqspi.Init.ClockPrescaler = 6; Проверять!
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
  hqspi.Init.FlashID = QSPI_FLASH_ID_1;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_DISABLE;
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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */

MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = RESET_ENABLE_CMD;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}
	return NO_ERROR;
}

MT25TL01G_Error_t Memory_Reset_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = MEMORY_RESET_CMD;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}
	return NO_ERROR;
}

MT25TL01G_Error_t Is_Ready_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)

{
	QSPI_CommandTypeDef command_send;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = READ_STATUS_REGISTER;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 2;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	QSPI_AutoPollingTypeDef config_send;
	config_send.Match = 0x0000;
	config_send.Mask = 0x0101;
	config_send.Interval = 0x10;
	config_send.StatusBytesSize = 2;
	config_send.MatchMode = QSPI_MATCH_MODE_AND;
	config_send.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;

	if (HAL_QSPI_AutoPolling(&hqspi, &command_send, &config_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_AUTOPOLLING; //возврат кода ошибки отправки автополинга
	}
	return NO_ERROR;
}

MT25TL01G_Error_t Enter_4Bytes_Address_Mode_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)

{
	QSPI_CommandTypeDef command_send;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = ENTER_4BYTE_ADDRESS_MODE;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}
	return NO_ERROR;
}

MT25TL01G_Error_t Read_Volatile_Configuration_Register_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t *data)
{
	QSPI_CommandTypeDef command_send;

		command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
		command_send.Instruction = READ_VOLATILE_CONFIGURATION_REGISTER;
		command_send.AddressMode = QSPI_ADDRESS_NONE;
		command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
		command_send.DummyCycles = 0;
		command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
		command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
		command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
		command_send.NbData = 2;

		if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
		{
			return ERROR_CMD; //возврат кода ошибки отправки команды
		}

		if(HAL_QSPI_Receive(qspi, (uint8_t*)data, DEFAULT_TIMEOUT)!=HAL_OK)
		{
			return ERROR_RECEIVE;
		}
		return NO_ERROR;

}

MT25TL01G_Error_t Write_Volatile_Configuration_Register_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send;

		command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
		command_send.Instruction = WRITE_VOLATILE_CONFIGURATION_REGISTER;
		command_send.AddressMode = QSPI_ADDRESS_NONE;
		command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
		command_send.DummyCycles = 0;
		command_send.NbData = 2;
		command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
		command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
		command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
		/*Отправка команды*/

		if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
		{
			return ERROR_CMD; //возврат кода ошибки отправки команды
		}

		if(HAL_QSPI_Transmit(qspi, (uint8_t *)&VCR, DEFAULT_TIMEOUT)!=HAL_OK)
		{
			return ERROR_TRANSMIT;
		}
		return NO_ERROR;
}

MT25TL01G_Error_t Write_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = WRITE_ENABLE;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;


	//Отправка команды
	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}
	return NO_ERROR;
}

MT25TL01G_Error_t Enter_Quad_Input_Output_Mode_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send;


	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = ENTER_QUAD_INPUT_OUTPUT_MODE;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}
	return NO_ERROR;
}


MT25TL01G_Error_t Dummy_Cycles_Config_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	Read_Volatile_Configuration_Register_cmd(qspi, MT25TL01G_QPI_MODE, &VCR);
	Write_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE);
	Write_Volatile_Configuration_Register_cmd(qspi, MT25TL01G_QPI_MODE);
	return NO_ERROR;
}

MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{
	QSPI_CommandTypeDef command_send;

		command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
		command_send.Instruction = DTR_QUAD_INPUT_OUTPUT_FASTREAD;
		command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	    command_send.Address           = Address;
	    command_send.AddressSize       = QSPI_ADDRESS_32_BITS;           // 4 байта
		command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		command_send.DataMode = QSPI_DATA_4_LINES;
		command_send.DummyCycles = 8 ;
		command_send.DdrMode = QSPI_DDR_MODE_ENABLE; // QSPI_DDR_MODE_DISABLE
		command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
		command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	    command_send.NbData = data_size;

		if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
		{
			return ERROR_CMD; //возврат кода ошибки отправки команды
		}
		if (HAL_QSPI_Receive(hqspi, data_p, DEFAULT_TIMEOUT) != HAL_OK)
		    return ERROR_RECEIVE;
		return NO_ERROR;
}

MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{



	QSPI_CommandTypeDef command_send = {0};

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = 0x12;
	command_send.Address = Address;
	command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.NbData = data_size;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}

	if (HAL_QSPI_Transmit(hqspi, data_p, DEFAULT_TIMEOUT) != HAL_OK) {
		return ERROR_TRANSMIT;
	}


	return NO_ERROR;

}


MT25TL01G_Error_t QSPI_EraseSector(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address)
{
    QSPI_CommandTypeDef command_send = {0};

    command_send.InstructionMode   = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
    command_send.Instruction       = 0x21;
    command_send.AddressMode       = (Mode == MT25TL01G_QPI_MODE) ? QSPI_ADDRESS_4_LINES : QSPI_ADDRESS_1_LINE;
    command_send.AddressSize       = QSPI_ADDRESS_32_BITS;
    command_send.Address           = Address;
    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    command_send.DataMode          = QSPI_DATA_NONE;
    command_send.DummyCycles       = 0;
    command_send.DdrMode           = QSPI_DDR_MODE_DISABLE;
    command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
    command_send.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
        return ERROR_CMD;

    return NO_ERROR;
}

MT25TL01G_Error_t QSPI_Write_MultiPage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{
    const uint32_t PAGE_SIZE = 256;

    uint32_t remaining_size = data_size;
    uint32_t current_address = Address;
    uint8_t* current_data_ptr = data_p;

    while (remaining_size > 0)
    {

        uint32_t offset_in_page = current_address % PAGE_SIZE;
        uint32_t bytes_to_write = PAGE_SIZE - offset_in_page;


        if (remaining_size < bytes_to_write) {
            bytes_to_write = remaining_size;
        }


        if (Write_Enable_cmd(hqspi, Mode) != NO_ERROR) {
            return ERROR_CMD;
        }


        if (QSPI_WritePage(hqspi, Mode, current_address, current_data_ptr, bytes_to_write, Timeout) != NO_ERROR) {
            return ERROR_TRANSMIT;
        }


        if (Is_Ready_cmd(hqspi, Mode) != NO_ERROR) {
            return ERROR_AUTOPOLLING;
        }


        current_address += bytes_to_write;
        current_data_ptr += bytes_to_write;
        remaining_size -= bytes_to_write;
    }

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
