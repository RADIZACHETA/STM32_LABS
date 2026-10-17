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
} MT25TL01G_Mode_t;

typedef enum
{
    NO_ERROR = 0,
    ERROR_CMD,
    ERROR_TRANSMIT,
    ERROR_RECEIVE,
    ERROR_AUTOPOLLING
} MT25TL01G_Error_t;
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
MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Reset_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Wait_Flash_Ready(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Enter_4Byte_Address_Mode(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Configure_Dummy_Cycles(QSPI_HandleTypeDef *qspi, uint8_t dummy_cycles_value);
MT25TL01G_Error_t Configure_Quad_Enable(QSPI_HandleTypeDef *qspi);
MT25TL01G_Error_t Enter_Quad_Mode(QSPI_HandleTypeDef *qspi);
MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode,
                                 uint32_t Address, uint8_t* data_p,
                                 uint32_t data_size, uint32_t Timeout);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */
#define RESET_ENABLE_CMD        0x66
#define MEMORY_RESET_CMD        0x99
#define DEFAULT_TIMEOUT         5000

#define ENTER_4BYTE_ADDR_CMD    0xB7
#define READ_VCR_CMD            0x85
#define WRITE_VCR_CMD           0x81
#define WRITE_ENABLE_CMD        0x06
#define READ_EVCR_CMD           0x65
#define WRITE_EVCR_CMD          0x61
#define ENTER_QUAD_CMD          0x38
#define READ_STATUS_REG_CMD     0x05

#define QUAD_IO_DTR_FAST_READ   0xED
#define DTR_DUMMY_CYCLES        6
#define VCR_DUMMY_VALUE         0x0F
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
