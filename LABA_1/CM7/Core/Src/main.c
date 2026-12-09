/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

typedef struct {
    GPIO_TypeDef* Port;   // 1. Указатель на порт
    uint8_t Pin1;         // 2. Номер 1 вывода порта
    uint8_t Pin2;         // 3. Номер 2 вывода порта
    uint32_t T;           // 4. T – время переключения (мс)
} Cross_TypeDef;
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
/* USER CODE BEGIN PV */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
HAL_StatusTypeDef Cross(Cross_TypeDef* cfg);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/
  */
HAL_StatusTypeDef Cross(Cross_TypeDef* cfg) {
    // 1. Проверка из задания: совпадение номеров выводов
    if (cfg->Pin1 == cfg->Pin2) {
        return HAL_ERROR;
    }

    // 2. Проверка из задания: время переключения > 2.5 секунд
    if (cfg->T > 2500) {
        return HAL_TIMEOUT;
    }

    // 3. Вычисляем парные пины (каждый пин + 2)
    uint8_t Pin1_pair = cfg->Pin1 + 2;
    uint8_t Pin2_pair = cfg->Pin2 + 2;

    // 4. Защита: проверка выхода за границы порта (максимум 15)
    if (Pin1_pair > 15 || Pin2_pair > 15) {
        return HAL_ERROR;
    }

    // 5. Вычисляем маски для всех 4 пинов
    uint16_t mask_group1 = (1 << cfg->Pin1) | (1 << Pin1_pair);  // Группа 1: Pin1 и Pin1+2
    uint16_t mask_group2 = (1 << cfg->Pin2) | (1 << Pin2_pair);  // Группа 2: Pin2 и Pin2+2

    // 6. Перекрёстное переключение групп

    // Фаза 1: горит Группа 1, Группа 2 выключена
    HAL_GPIO_WritePin(cfg->Port, mask_group1, GPIO_PIN_RESET);  // Включить (активный низкий)
    HAL_GPIO_WritePin(cfg->Port, mask_group2, GPIO_PIN_SET);    // Выключить
    HAL_Delay(cfg->T);

    // Фаза 2: горит Группа 2, Группа 1 выключена
    HAL_GPIO_WritePin(cfg->Port, mask_group1, GPIO_PIN_SET);    // Выключить
    HAL_GPIO_WritePin(cfg->Port, mask_group2, GPIO_PIN_RESET);  // Включить (активный низкий)
    HAL_Delay(cfg->T);

    return HAL_OK;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  // Создание экземпляра структуры
  Cross_TypeDef myCrossConfig;
  myCrossConfig.Port = GPIOI;
  myCrossConfig.Pin1 = 12;   // GREEN_LED (PI12) → пара PI14
  myCrossConfig.Pin2 = 13;   // LED_13 (PI13)    → пара PI15
  myCrossConfig.T = 500;     // 500 мс

  HAL_StatusTypeDef result;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
  // Гасим все светодиоды перед началом
  HAL_GPIO_WritePin(GPIOI, GREEN_LED_Pin | LED_13_Pin | LED_14_Pin | LED_15_Pin, GPIO_PIN_SET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      result = Cross(&myCrossConfig);

      // Обработка результатов
      if (result == HAL_ERROR) {
          // Ошибка: совпадение пинов или выход за границы (>15)
          // Индикация: быстрое мигание всеми светодиодами
          HAL_GPIO_TogglePin(GPIOI, GREEN_LED_Pin | LED_13_Pin | LED_14_Pin | LED_15_Pin);
          HAL_Delay(100);
      } else if (result == HAL_TIMEOUT) {
          // Таймаут: T > 2500 мс
          // Индикация: медленное мигание всеми светодиодами
          HAL_GPIO_TogglePin(GPIOI, GREEN_LED_Pin | LED_13_Pin | LED_14_Pin | LED_15_Pin);
          HAL_Delay(500);
      }

      HAL_Delay(100);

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

  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 32;
  RCC_OscInitStruct.PLL.PLLN = 495;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 8050;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    Error_Handler();
  }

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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

  HAL_GPIO_WritePin(GPIOI, GREEN_LED_Pin|LED_13_Pin|LED_14_Pin|LED_15_Pin, GPIO_PIN_SET);

  GPIO_InitStruct.Pin = BUTTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BUTTON_GPIO_Port, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GREEN_LED_Pin|LED_13_Pin|LED_14_Pin|LED_15_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* USER CODE BEGIN 4 */
/* USER CODE END 4 */

void Error_Handler(void)
{
  __disable_irq();
  while (1) { }
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
