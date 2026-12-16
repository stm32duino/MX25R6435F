/**
  ******************************************************************************
  * @file    mx25r6435f_driver.h
  * @brief   This file contains the common defines and functions prototypes for
  *          the mx25r6435f_driver.c driver.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _MX25R6435F_DRIVER_H
#define _MX25R6435F_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32_def.h"
#include "PeripheralPins.h"
#include "mx25r6435f_desc.h"

/* Exported constants --------------------------------------------------------*/
#if defined(OCTOSPI1) || defined(OCTOSPI2)
#define OCTOSPI
#define XSPI_HandleTypeDef  OSPI_HandleTypeDef
#define XSPI_TypeDef        OCTOSPI_TypeDef
#define PinMap_XSPI_DATA0   PinMap_OCTOSPI_DATA0
#define PinMap_XSPI_DATA1   PinMap_OCTOSPI_DATA1
#define PinMap_XSPI_DATA2   PinMap_OCTOSPI_DATA2
#define PinMap_XSPI_DATA3   PinMap_OCTOSPI_DATA3
#define PinMap_XSPI_SCLK    PinMap_OCTOSPI_SCLK
#if defined(STM32_CORE_VERSION) && (STM32_CORE_VERSION  > 0x03000000)
#define PinMap_XSPI_NCS1    PinMap_OCTOSPI_NCS1
#else
#define PinMap_XSPI_NCS1    PinMap_OCTOSPI_SSEL
#endif
#define HAL_XSPI_Init       HAL_OSPI_Init
#define HAL_XSPI_DeInit     HAL_OSPI_DeInit
#define HAL_XSPI_TIMEOUT_DEFAULT_VALUE HAL_OSPI_TIMEOUT_DEFAULT_VALUE
#define HAL_XSPI_Command    HAL_OSPI_Command
#define HAL_XSPI_Transmit   HAL_OSPI_Transmit
#define HAL_XSPI_Receive    HAL_OSPI_Receive
#elif defined(QUADSPI)
#define XSPI_HandleTypeDef  QSPI_HandleTypeDef
#define XSPI_TypeDef        QUADSPI_TypeDef

#if defined(STM32_CORE_VERSION) && (STM32_CORE_VERSION  > 0x03000000)
#define PinMap_XSPI_DATA0   PinMap_QUADSPI_DATA0
#define PinMap_XSPI_DATA1   PinMap_QUADSPI_DATA1
#define PinMap_XSPI_DATA2   PinMap_QUADSPI_DATA2
#define PinMap_XSPI_DATA3   PinMap_QUADSPI_DATA3
#define PinMap_XSPI_SCLK    PinMap_QUADSPI_SCLK
#define PinMap_XSPI_NCS1    PinMap_QUADSPI_NCS1
#elif defined(STM32_CORE_VERSION) && (STM32_CORE_VERSION  > 0x01090000)
#define PinMap_XSPI_DATA0   PinMap_QUADSPI_DATA0
#define PinMap_XSPI_DATA1   PinMap_QUADSPI_DATA1
#define PinMap_XSPI_DATA2   PinMap_QUADSPI_DATA2
#define PinMap_XSPI_DATA3   PinMap_QUADSPI_DATA3
#define PinMap_XSPI_SCLK    PinMap_QUADSPI_SCLK
#define PinMap_XSPI_NCS1    PinMap_QUADSPI_SSEL
#else
#define PinMap_XSPI_DATA0   PinMap_QUADSPI
#define PinMap_XSPI_DATA1   PinMap_QUADSPI
#define PinMap_XSPI_DATA2   PinMap_QUADSPI
#define PinMap_XSPI_DATA3   PinMap_QUADSPI
#define PinMap_XSPI_SCLK    PinMap_QUADSPI
#define PinMap_XSPI_NCS1    PinMap_QUADSPI
#endif
#define HAL_XSPI_Init       HAL_QSPI_Init
#define HAL_XSPI_DeInit     HAL_QSPI_DeInit
#define HAL_XSPI_TIMEOUT_DEFAULT_VALUE HAL_QPSI_TIMEOUT_DEFAULT_VALUE
#define HAL_XSPI_Command    HAL_QSPI_Command
#define HAL_XSPI_Transmit   HAL_QSPI_Transmit
#define HAL_XSPI_Receive    HAL_QSPI_Receive
#else
#error "QSPI feature not available. MX25R6435F library compilation failed."
#endif /* OCTOSPIx */

/* QSPI Error codes */
#define QSPI_OK            ((uint8_t)0x00) /*!< Operation succeeded */
#define QSPI_ERROR         ((uint8_t)0x01) /*!< Operation failed */
#define QSPI_BUSY          ((uint8_t)0x02) /*!< Memory is busy */
#define QSPI_NOT_SUPPORTED ((uint8_t)0x04) /*!< Operation not supported */
#define QSPI_SUSPENDED     ((uint8_t)0x08) /*!< Erase operation is suspended */

/* Exported types ------------------------------------------------------------*/
/** QSPI Info */
typedef struct {
  uint32_t FlashSize;          /*!< Size of the flash */
  uint32_t EraseSectorSize;    /*!< Size of sectors for the erase operation */
  uint32_t EraseSectorsNumber; /*!< Number of sectors for the erase operation */
  uint32_t ProgPageSize;       /*!< Size of pages for the program operation */
  uint32_t ProgPagesNumber;    /*!< Number of pages for the program operation */
} QSPI_Info;

/** QSPI (or OctoSPI) interface context: HAL handle and pins */
typedef struct {
  XSPI_HandleTypeDef handle; /*!< HAL xSPI handle */
  XSPI_TypeDef *qspi;        /*!< xSPI peripheral instance */
  PinName pin_d0;            /*!< IO0 pin */
  PinName pin_d1;            /*!< IO1 pin */
  PinName pin_d2;            /*!< IO2 pin */
  PinName pin_d3;            /*!< IO3 pin */
  PinName pin_sclk;          /*!< Clock pin */
  PinName pin_ssel;          /*!< Chip select pin */
} QSPI_t;

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initializes the QSPI interface.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_Init(QSPI_t *obj);

/**
  * @brief  De-Initializes the QSPI interface.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_DeInit(QSPI_t *obj);

/**
  * @brief  Reads an amount of data from the QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @param  pData    : Pointer to data to be read
  * @param  ReadAddr : Read start address
  * @param  Size     : Size of data to read
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_Read(QSPI_t *obj, uint8_t *pData, uint32_t ReadAddr, uint32_t Size);

/**
  * @brief  Writes an amount of data to the QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @param  pData     : Pointer to data to be written
  * @param  WriteAddr : Write start address
  * @param  Size      : Size of data to write
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_Write(QSPI_t *obj, uint8_t *pData, uint32_t WriteAddr, uint32_t Size);

/**
  * @brief  Erases the specified block of the QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @param  BlockAddress : Block address to erase
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_Erase_Block(QSPI_t *obj, uint32_t BlockAddress);

/**
  * @brief  Erases the specified sector of the QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @param  Sector : Sector address to erase (0 to 255)
  * @retval QSPI memory status
  * @note This function is non blocking meaning that sector erase
  *       operation is started but not completed when the function
  *       returns. Application has to call BSP_QSPI_GetStatus()
  *       to know when the device is available again (i.e. erase operation
  *       completed).
  */
uint8_t BSP_QSPI_Erase_Sector(QSPI_t *obj, uint32_t Sector);

/**
  * @brief  Erases the entire QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_Erase_Chip(QSPI_t *obj);

/**
  * @brief  Reads current status of the QSPI memory.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_GetStatus(QSPI_t *obj);

/**
  * @brief  Return the configuration of the QSPI memory.
  * @param  pInfo : pointer on the configuration structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_GetInfo(QSPI_Info *pInfo);

/**
  * @brief  Configure the QSPI in memory-mapped mode
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_EnableMemoryMappedMode(QSPI_t *obj);

/**
  * @brief  This function suspends an ongoing erase command.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_SuspendErase(QSPI_t *obj);

/**
  * @brief  This function resumes a paused erase command.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_ResumeErase(QSPI_t *obj);

/**
  * @brief  This function enter the QSPI memory in deep power down mode.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_EnterDeepPowerDown(QSPI_t *obj);

/**
  * @brief  This function leave the QSPI memory from deep power down mode.
  * @param  obj : pointer to QSPI_t structure
  * @retval QSPI memory status
  */
uint8_t BSP_QSPI_LeaveDeepPowerDown(QSPI_t *obj);

/**
  * @brief  Initializes the QSPI MSP: clocks and GPIO pins.
  *         Weak function, it can be redefined by the application.
  * @param  obj : pointer to QSPI_t structure
  */
void BSP_QSPI_MspInit(QSPI_t *obj);

/**
  * @brief  De-Initializes the QSPI MSP: clocks and GPIO pins.
  *         Weak function, it can be redefined by the application.
  * @param  obj : pointer to QSPI_t structure
  */
void BSP_QSPI_MspDeInit(QSPI_t *obj);

#ifdef __cplusplus
}
#endif

#endif /* _MX25R6435F_DRIVER_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
