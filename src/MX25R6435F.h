/**
  ******************************************************************************
  * @file    MX25R6435F.h
  * @brief   MX25R6435F library for STM32 Arduino
  *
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

#ifndef _MX25R6435F_H_
#define _MX25R6435F_H_

#include "Arduino.h"
#include "mx25r6435f_driver.h"

/*
 * For backward compatibility define the xSPI pins used by:
 * B-L475E-IOT01A and B-L4S5I-IOT01A
 *
 * Each pin can be redefined, using build_opt.h or hal_conf_extra.h, before
 * this header is included. They are the default values of begin() arguments.
 */
#ifndef MX25R6435F_D0
  #define MX25R6435F_D0           PE12  /*!< Default IO0 pin */
#endif
#ifndef MX25R6435F_D1
  #define MX25R6435F_D1           PE13  /*!< Default IO1 pin */
#endif
#ifndef MX25R6435F_D2
  #define MX25R6435F_D2           PE14  /*!< Default IO2 pin */
#endif
#ifndef MX25R6435F_D3
  #define MX25R6435F_D3           PE15  /*!< Default IO3 pin */
#endif
#ifndef MX25R6435F_SCLK
  #define MX25R6435F_SCLK         PE10  /*!< Default clock pin */
#endif
#ifndef MX25R6435F_SSEL
  #define MX25R6435F_SSEL         PE11  /*!< Default chip select pin */
#endif

/**
  * @brief  Memory configuration parameters, to be used with
  *         MX25R6435FClass::info().
  */
typedef enum {
  MEMORY_SIZE,          /*!< Total size of the memory in bytes */
  MEMORY_SECTOR_SIZE,   /*!< Size of an erase sector in bytes */
  MEMORY_SECTOR_NUMBER, /*!< Number of erase sectors */
  MEMORY_PAGE_SIZE,     /*!< Size of a program page in bytes */
  MEMORY_PAGE_NUMBER    /*!< Number of program pages */
} memory_info_t;

/* Memory Error codes */
#define MEMORY_OK             QSPI_OK             /*!< Operation succeeded */
#define MEMORY_ERROR          QSPI_ERROR          /*!< Operation failed or memory not initialized */
#define MEMORY_BUSY           QSPI_BUSY           /*!< Memory is busy (operation in progress) */
#define MEMORY_NOT_SUPPORTED  QSPI_NOT_SUPPORTED  /*!< Operation not supported */
#define MEMORY_SUSPENDED      QSPI_SUSPENDED      /*!< Erase operation is suspended */

/*! Base address of the memory in mapped mode */
#define MEMORY_MAPPED_ADDRESS ((uint32_t)0x90000000)

/**
  * @brief  Driver for the MX25R6435F Quad-SPI NOR Flash memory, connected to
  *         the Quad-SPI or Octo-SPI interface of the STM32.
  *         Use the global instance #MX25R6435F.
  */
class MX25R6435FClass {
  public:
    MX25R6435FClass();

    /**
      * @brief  Sets the four data pins of the xSPI interface.
      *         Has to be called before begin().
      * @param  data0 : Arduino pin number of the IO0 pin
      * @param  data1 : Arduino pin number of the IO1 pin
      * @param  data2 : Arduino pin number of the IO2 pin
      * @param  data3 : Arduino pin number of the IO3 pin
      */
    void setDx(uint32_t data0, uint32_t data1, uint32_t data2, uint32_t data3)
    {
      _qspi.pin_d0 = digitalPinToPinName(data0);
      _qspi.pin_d1 = digitalPinToPinName(data1);
      _qspi.pin_d2 = digitalPinToPinName(data2);
      _qspi.pin_d3 = digitalPinToPinName(data3);
    };

    /**
      * @brief  Sets the clock pin of the xSPI interface.
      *         Has to be called before begin().
      * @param  sclk : Arduino pin number of the clock pin
      */
    void setSCLK(uint32_t sclk)
    {
      _qspi.pin_sclk = digitalPinToPinName(sclk);
    };

    /**
      * @brief  Sets the chip select pin of the xSPI interface.
      *         Has to be called before begin().
      * @param  ssel : Arduino pin number of the chip select pin
      */
    void setSSEL(uint32_t ssel)
    {
      _qspi.pin_ssel = digitalPinToPinName(ssel);
    };


    /**
      * @brief  Sets the four data pins of the xSPI interface.
      *         Has to be called before begin().
      * @param  data0 : PinName of the IO0 pin
      * @param  data1 : PinName of the IO1 pin
      * @param  data2 : PinName of the IO2 pin
      * @param  data3 : PinName of the IO3 pin
      */
    void setDx(PinName data0, PinName data1, PinName data2, PinName data3)
    {
      _qspi.pin_d0 = (data0);
      _qspi.pin_d1 = (data1);
      _qspi.pin_d2 = (data2);
      _qspi.pin_d3 = (data3);
    };

    /**
      * @brief  Sets the clock pin of the xSPI interface.
      *         Has to be called before begin().
      * @param  sclk : PinName of the clock pin
      */
    void setSCLK(PinName sclk)
    {
      _qspi.pin_sclk = (sclk);
    };

    /**
      * @brief  Sets the chip select pin of the xSPI interface.
      *         Has to be called before begin().
      * @param  ssel : PinName of the chip select pin
      */
    void setSSEL(PinName ssel)
    {
      _qspi.pin_ssel = (ssel);
    };

    /**
      * @brief  Initializes the memory interface.
      *         The pins given as arguments override the ones set by the
      *         setDx(), setSCLK() and setSSEL() methods.
      *         The read, write and erase methods fail until the memory is
      *         successfully initialized.
      * @param  data0 : Arduino pin number of the IO0 pin
      * @param  data1 : Arduino pin number of the IO1 pin
      * @param  data2 : Arduino pin number of the IO2 pin
      * @param  data3 : Arduino pin number of the IO3 pin
      * @param  sclk  : Arduino pin number of the clock pin
      * @param  ssel  : Arduino pin number of the chip select pin
      * @note   The default pins are the ones defined by #MX25R6435F_D0,
      *         #MX25R6435F_D1, #MX25R6435F_D2, #MX25R6435F_D3,
      *         #MX25R6435F_SCLK and #MX25R6435F_SSEL.
      */
    void begin(uint8_t data0 = MX25R6435F_D0, uint8_t data1 = MX25R6435F_D1, uint8_t data2 = MX25R6435F_D2, uint8_t data3 = MX25R6435F_D3, uint8_t sclk = MX25R6435F_SCLK, uint8_t ssel = MX25R6435F_SSEL);

    /**
      * @brief  De-Initializes the memory interface.
      */
    void end(void);

    /**
      * @brief  Writes one byte to the memory.
      * @param  data      : data to be written
      * @param  addr      : Write start address
      * @retval number of data written. 0 indicates a failure.
      */
    uint32_t write(uint8_t data, uint32_t addr);

    /**
      * @brief  Writes an amount of data to the memory.
      * @param  pData     : Pointer to data to be written
      * @param  addr : Write start address
      * @param  size      : Size of data to write
      * @retval number of data written. 0 indicates a failure.
      */
    uint32_t write(uint8_t *pData, uint32_t addr, uint32_t size);

    /**
      * @brief  Reads one byte from the memory.
      * @param  addr : Read start address
      * @retval data read
      */
    uint8_t read(uint32_t addr);

    /**
      * @brief  Reads an amount of data from the memory.
      * @param  pData    : Pointer to data to be read
      * @param  addr     : Read start address
      * @param  size     : Size of data to read
      */
    void read(uint8_t *pData, uint32_t addr, uint32_t size);

    /**
      * @brief  Configure the memory in mapped mode
      * @retval pointer to the memory
      */
    uint8_t *mapped(void);

    /**
      * @brief  Erases the specified block of the memory.
      * @param  addr : Block address to erase
      * @retval memory status
      */
    uint8_t erase(uint32_t addr);

    /**
      * @brief  Erases the entire memory.
      * @retval memory status
      */
    uint8_t eraseChip(void);

    /**
      * @brief  Erases the specified sector of the memory.
      * @param  sector : Sector address to erase
      * @retval memory status
      * @note This function is non blocking meaning that sector erase
      *       operation is started but not completed when the function
      *       returns. Application has to call BSP_QSPI_GetStatus()
      *       to know when the device is available again (i.e. erase operation
      *       completed).
      */
    uint8_t eraseSector(uint32_t sector);

    /**
      * @brief  This function suspends an ongoing eraseSector command.
      * @retval memory status
      */
    uint8_t suspendErase(void);

    /**
      * @brief  This function resumes a paused eraseSector command.
      * @retval memory status
      */
    uint8_t resumeErase(void);

    /**
      * @brief  This function enter the memory in deep power down mode.
      * @retval memory status
      */
    uint8_t sleep(void);

    /**
      * @brief  This function leave the memory from deep power down mode.
      * @retval memory status
      */
    uint8_t wakeup(void);

    /**
      * @brief  Reads the current status of the memory.
      * @retval memory status: #MEMORY_OK, #MEMORY_BUSY, #MEMORY_SUSPENDED
      *         or #MEMORY_ERROR
      */
    uint8_t status(void);

    /**
      * @brief  Return the configuration of the memory.
      * @param  info :  value to read. This parameter should be a value of
      *                 memory_info_t.
      * @retval configuration value read
      */
    uint32_t info(memory_info_t info);

    /**
      * @brief  Returns the total size of the memory.
      * @retval size of the memory in bytes
      */
    uint32_t length(void);

  private:
    uint8_t initDone;
    QSPI_t _qspi;
};

/** Global instance of the MX25R6435F driver */
extern MX25R6435FClass MX25R6435F;

#endif /* _MX25R6435F_H_ */
