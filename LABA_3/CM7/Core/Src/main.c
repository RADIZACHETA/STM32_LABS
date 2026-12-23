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
 /* 10.12.2026
  * Параметры SD Карты:
  * CardType - High Capacity (от 2 ГБ до 32 ГБ)
  * CardVersion - Версия 2.х
  * Class - 1461
  * BlockNbr - 15269888 - емкость примерно 7,28 ГБ
  *
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"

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

SD_HandleTypeDef hsd1;

/* USER CODE BEGIN PV */
FATFS fileSystem;
FIL filetest;
uint8_t filetext[12] = "I Love STM32";
UINT testbyte;
FRESULT result;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SDMMC1_SD_Init(void);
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
int vot_takay_sobachka = 66;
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
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
uint8_t dst[512]; // Объявляем массив
uint8_t Radizacheta;


 if(HAL_SD_ReadBlocks(&hsd1, dst, 0, 1, HAL_MAX_DELAY) != HAL_OK) // Считываем нулевой сектор в массив
{
	Error_Handler();
}


char BS_FilSysType[9];
for (int i = 0; i < 8; i++)
{
	BS_FilSysType[i] = dst[82 + i];
}
BS_FilSysType[8] = '\0';


uint16_t BPB_BytsPerSec = (dst[12] << 8) | dst[11];

uint8_t BPB_SecPerClus = dst[13];

uint8_t BPB_NumFATs = dst[16];

uint16_t BPB_RsvdSecCnt = (dst[15] << 8) | dst[14];

uint32_t BPB_FATSz32 = (dst[39] << 24) | (dst[38] << 16) | (dst[37] << 8) | dst[36];

uint32_t BPB_RootClus = (dst[47] << 24) | (dst[46] << 16) | (dst[45] << 8) | dst[44];

uint32_t FAT1_start_sector = 0 + BPB_RsvdSecCnt; // Адрес первой FAT-таблицы

uint32_t FAT2_start_sector = FAT1_start_sector + BPB_FATSz32; // Адрес второй FAT-таблицы

uint32_t DataRegion_start_sector = FAT2_start_sector + BPB_FATSz32; // Адрес начала области данных

uint32_t RootDir_start_sector = DataRegion_start_sector + (BPB_RootClus - 2) * BPB_SecPerClus;

uint32_t ClusterSize_bytes = BPB_SecPerClus * BPB_BytsPerSec;

if(HAL_SD_ReadBlocks(&hsd1, dst, 0, 1, HAL_MAX_DELAY) != HAL_OK)
{
	Error_Handler();
}



/*if(f_mount(&fileSystem, SDPath, 1) == FR_OK)
{
	uint8_t path[13] = "testfile.txt";
	path[12] = '\0';
	result = f_open(&filetest, (char*)path, FA_WRITE | FA_CREATE_ALWAYS);
	result = f_write(&filetest, filetext, 12, &testbyte);
	result = f_close(&filetest);
}

if(HAL_SD_ReadBlocks(&hsd1, dst, RootDir_start_sector, 1, HAL_MAX_DELAY) != HAL_OK)
{
	Error_Handler();
}

*/
/*uint8_t STM_READ[50];

if(f_mount(&fileSystem, SDPath, 1) == FR_OK)
{
	uint8_t path[13] = "FATFST~1.txt";
	path[12] = '\0';
	result = f_open(&filetest, (char*)path, FA_READ);

	if (result == FR_OK)
	{
		result = f_read(&filetest, STM_READ, sizeof(STM_READ), &testbyte);
		result = f_close(&filetest);
	}
} */



uint8_t image_buffer[30054];

if (f_mount(&fileSystem, SDPath, 1) == FR_OK)
{
    result = f_open(&filetest, "red.bmp", FA_READ);

    if (result == FR_OK)
    {

        UINT bytes_read;
        for (int i = 0; i < 59; i++)
        {
            UINT read_size = 512;
            if (i == 58)
            {
                read_size = 30054 - (58 * 512);
            }

            result = f_read(&filetest, &image_buffer[i * 512], read_size, &bytes_read);

            if (result != FR_OK)
            {
                break;
            }
        }

        result = f_close(&filetest);
    }

    for (int y = 40; y < 60; y++)
    {
        for (int x = 40; x < 60; x++)
        {

            int pixel_offset = 54 + (y * 100 + x) * 3;

            image_buffer[pixel_offset + 0] = 0xFF;  // Синий
            image_buffer[pixel_offset + 1] = 0x00;  // Зеленый
            image_buffer[pixel_offset + 2] = 0x00;  // Красный
        }
    }

    result = f_open(&filetest, "red.bmp", FA_WRITE);

    if (result == FR_OK)
    {
        UINT bytes_written;
        for (int i = 0; i < 59; i++)
        {
            UINT write_size = 512;
            if (i == 58)
            {
                write_size = 30054 - (58 * 512);
            }

            result = f_write(&filetest, &image_buffer[i * 512], write_size, &bytes_written);

            if (result != FR_OK)
            {
                break;
            }
        }

        result = f_close(&filetest);
    }
}

if(HAL_SD_ReadBlocks(&hsd1, dst, RootDir_start_sector, 1, HAL_MAX_DELAY) != HAL_OK)
{
	Error_Handler();
}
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
  RCC_OscInitStruct.PLL.PLLQ = 10;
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
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 4;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */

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
