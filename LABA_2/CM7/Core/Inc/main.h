/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
typedef enum
{
MT25TL01G_SPI_MODE = 0,
MT25TL01G_SPI_2IO_MODE,
MT25TL01G_SPI_4IO_MODE,
MT25TL01G_QPI_MODE
}MT25TL01G_Mode_t; //тип данных для выбора режимов работы интерфейса
typedef enum
{
NO_ERROR = 0,
ERROR_CMD,
ERROR_TRANSMIT,
ERROR_RECEIVE,
ERROR_AUTOPOLLING
}MT25TL01G_Error_t; //тип данных для классификации кодов ошибки

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */
#define RESET_ENABLE_CMD                      0x66
#define MEMORY_RESET_CMD                      0x99
#define DEFAULT_TIMEOUT                       5000

#define READ_STATUS_REGISTER                  0x05
#define ENTER_4BYTE_ADDRESS_MODE              0xB7
#define READ_VOLATILE_CONFIGURATION_REGISTER  0x85
#define WRITE_ENABLE                          0x06
#define WRITE_VOLATILE_CONFIGURATION_REGISTER 0x81
#define ENTER_QUAD_INPUT_OUTPUT_MODE          0x35

#define DTR_QUAD_INPUT_OUTPUT_FASTREAD        0xED
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
