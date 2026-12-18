/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32h747i_discovery_bus.h"
#include "stm32h747i_discovery_qspi.h"
#include "stm32h747i_discovery_lcd.h"
#include "stm32h747i_discovery.h"
#include "stm32_lcd.h"
#include "cave16b565.h"
#include "2026_NIKS_Chrismas program24b.h"
#include "2026_NIKS_Chrismas program32.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
  // ADV7180 8-bit shifted I2C address (0x40 if ALSB=0, 0x42 if ALSB=1)
#define ADV7180_I2C_ADDR                0x40
#define SDRAM_BANK_ADDR                 ((uint32_t)0xD0000000)
#define SDRAM_MODEREG_BURST_LENGTH_1    ((uint16_t)0x0000)
#define SDRAM_MODEREG_BURST_TYPE_SEQ    ((uint16_t)0x0000)
#define SDRAM_MODEREG_CAS_LATENCY_3     ((uint16_t)0x0030)
#define SDRAM_MODEREG_OPERATING_MODE_STD ((uint16_t)0x0000)
#define SDRAM_MODEREG_WRITEBURST_SINGLE ((uint16_t)0x0200)

#define SDRAM_BASE_ADDR  ((uint32_t)0xD0000000)
#define TEST_WORDS       (1024 * 256) // Test first 1 MB (256K x 32-bit words)
/* DUAL_CORE_BOOT_SYNC_SEQUENCE: Define for dual core boot synchronization    */
/*                             demonstration code based on hardware semaphore */
/* This define is present in both CM7/CM4 projects                            */
/* To comment when developping/debugging on a single core                     */
#define DUAL_CORE_BOOT_SYNC_SEQUENCE

#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define DCMI_CAPTURE_ADDR  0xD0800000
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

DCMI_HandleTypeDef hdcmi;
DMA_HandleTypeDef hdma_dcmi;

DMA2D_HandleTypeDef hdma2d;

SDRAM_HandleTypeDef hsdram2;

/* USER CODE BEGIN PV */
volatile uint8_t frame_ready;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_DCMI_Init(void);
static void MX_FMC_Init(void);
static void MX_DMA2D_Init(void);
/* USER CODE BEGIN PFP */
void BSP_SDRAM_Initialization_Sequence(SDRAM_HandleTypeDef *hsdram);
uint8_t Test_SDRAM(void);
static int32_t ADV7180_Write(uint8_t reg, uint8_t val);
int32_t ADV7180_Init(uint8_t free_run_test);
static inline uint32_t yuv2argb(int y, int cb, int cr);
static void ConvertFrame(void);
static inline uint8_t clamp8(int v);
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

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
//#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
  //int32_t timeout;
//#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
/* USER CODE END Boot_Mode_Sequence_0 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
//#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  //timeout = 0xFFFF;
  //while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  //if ( timeout < 0 )
 // {
 // Error_Handler();
 // }
//#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
//#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
//__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
//HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
//HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
//timeout = 0xFFFF;
//while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
//if ( timeout < 0 )
//{
//Error_Handler();
//}
//#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_DCMI_Init();
  //MX_FMC_Init();
  MX_DMA2D_Init();
  /* USER CODE BEGIN 2 */
  BSP_LED_Init(LED1);
  BSP_LED_Init(LED2);
  __HAL_RCC_DMA2D_CLK_ENABLE();
  if (BSP_LCD_Init(0, LCD_ORIENTATION_LANDSCAPE) != BSP_ERROR_NONE) {
      Error_Handler();
  }

  UTIL_LCD_SetFuncDriver(&LCD_Driver);
  UTIL_LCD_SetLayer(0);
  UTIL_LCD_Clear(UTIL_LCD_COLOR_BLACK);
  BSP_LCD_DisplayOn(0);

  BSP_QSPI_Init_t qspi_init = {
      .InterfaceMode = MT25TL01G_SPI_MODE,
      .TransferRate  = MT25TL01G_STR_TRANSFER,
      .DualFlashMode = MT25TL01G_DUALFLASH_ENABLE
  };


  if (BSP_QSPI_Init(0, &qspi_init) != BSP_ERROR_NONE) {
      Error_Handler();
  }

  if (BSP_QSPI_EnableMemoryMappedMode(0) != BSP_ERROR_NONE) {
      Error_Handler();
  }

  //UTIL_LCD_DrawBitmap(0, 0, (uint8_t *)nikchristmas);

  BSP_I2C4_Init();
  MX_DMA2D_Init();



  ADV7180_Init(1);

  //uint32_t *ycbcr_buf = (uint32_t *)0xD0800000;
 // for (uint32_t i = 0; i < (720 * 240 * 2) / 4; i++) {
      //ycbcr_buf[i] = 0xEB80EB80;
  //}

  // Run DMA2D once BEFORE starting DCMI

// Start continuous capture (720x480 YCbCr 4:2:2 = 691,200 bytes = 172,800 32-bit words)
if (HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_CONTINUOUS, DCMI_CAPTURE_ADDR, (720 * 240 * 2) / 4) != HAL_OK) {
    Error_Handler();
}

  //Test_SDRAM();
  //ADV7180_Init(&hi2c4);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

	  	BSP_LED_On(LED1);
	  	if (frame_ready) { frame_ready = 0; ConvertFrame(); }
	    //HAL_Delay(500);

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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 2;
  RCC_OscInitStruct.PLL.PLLN = 64;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief DCMI Initialization Function
  * @param None
  * @retval None
  */
static void MX_DCMI_Init(void)
{

  /* USER CODE BEGIN DCMI_Init 0 */

  /* USER CODE END DCMI_Init 0 */

  /* USER CODE BEGIN DCMI_Init 1 */

  /* USER CODE END DCMI_Init 1 */
  hdcmi.Instance = DCMI;
  hdcmi.Init.SynchroMode = DCMI_SYNCHRO_EMBEDDED;
  hdcmi.Init.PCKPolarity = DCMI_PCKPOLARITY_RISING;
  hdcmi.Init.CaptureRate = DCMI_CR_ALL_FRAME;
  hdcmi.Init.ExtendedDataMode = DCMI_EXTEND_DATA_8B;
  hdcmi.Init.SyncroCode.FrameEndCode = 0xB6;
  hdcmi.Init.SyncroCode.FrameStartCode = 0xAB;
  hdcmi.Init.SyncroCode.LineStartCode = 0x80;
  hdcmi.Init.SyncroCode.LineEndCode = 0x9D;
  hdcmi.Init.JPEGMode = DCMI_JPEG_DISABLE;
  hdcmi.Init.ByteSelectMode = DCMI_BSM_ALL;
  hdcmi.Init.ByteSelectStart = DCMI_OEBS_ODD;
  hdcmi.Init.LineSelectMode = DCMI_LSM_ALL;
  hdcmi.Init.LineSelectStart = DCMI_OELS_ODD;
  if (HAL_DCMI_Init(&hdcmi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DCMI_Init 2 */

  /* USER CODE END DCMI_Init 2 */

}

/**
  * @brief DMA2D Initialization Function
  * @param None
  * @retval None
  */
static void MX_DMA2D_Init(void)
{

  /* USER CODE BEGIN DMA2D_Init 0 */

  /* USER CODE END DMA2D_Init 0 */

  /* USER CODE BEGIN DMA2D_Init 1 */

  /* USER CODE END DMA2D_Init 1 */
  hdma2d.Instance = DMA2D;
  hdma2d.Init.Mode = DMA2D_M2M_PFC;
  hdma2d.Init.ColorMode = DMA2D_OUTPUT_ARGB8888;
  hdma2d.Init.OutputOffset = 80;
  hdma2d.LayerCfg[1].InputOffset = 0;
  hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_YCBCR;
  hdma2d.LayerCfg[1].AlphaMode = DMA2D_REPLACE_ALPHA;
  hdma2d.LayerCfg[1].InputAlpha = 0xFF;
  hdma2d.LayerCfg[1].AlphaInverted = DMA2D_REGULAR_ALPHA;
  hdma2d.LayerCfg[1].RedBlueSwap = DMA2D_RB_REGULAR;
  hdma2d.LayerCfg[1].ChromaSubSampling = DMA2D_CSS_422;
  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DMA2D_ConfigLayer(&hdma2d, 1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DMA2D_Init 2 */

  /* USER CODE END DMA2D_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);

}

/* FMC initialization function */
void MX_FMC_Init(void)
{

  /* USER CODE BEGIN FMC_Init 0 */

  /* USER CODE END FMC_Init 0 */

  FMC_SDRAM_TimingTypeDef SdramTiming = {0};

  /* USER CODE BEGIN FMC_Init 1 */

  /* USER CODE END FMC_Init 1 */

  /** Perform the SDRAM2 memory initialization sequence
  */
  hsdram2.Instance = FMC_SDRAM_DEVICE;
  /* hsdram2.Init */
  hsdram2.Init.SDBank = FMC_SDRAM_BANK2;
  hsdram2.Init.ColumnBitsNumber = FMC_SDRAM_COLUMN_BITS_NUM_9;
  hsdram2.Init.RowBitsNumber = FMC_SDRAM_ROW_BITS_NUM_13;
  hsdram2.Init.MemoryDataWidth = FMC_SDRAM_MEM_BUS_WIDTH_32;
  hsdram2.Init.InternalBankNumber = FMC_SDRAM_INTERN_BANKS_NUM_4;
  hsdram2.Init.CASLatency = FMC_SDRAM_CAS_LATENCY_3;
  hsdram2.Init.WriteProtection = FMC_SDRAM_WRITE_PROTECTION_DISABLE;
  hsdram2.Init.SDClockPeriod = FMC_SDRAM_CLOCK_PERIOD_2;
  hsdram2.Init.ReadBurst = FMC_SDRAM_RBURST_ENABLE;
  hsdram2.Init.ReadPipeDelay = FMC_SDRAM_RPIPE_DELAY_1;
  /* SdramTiming */
  SdramTiming.LoadToActiveDelay = 2;
  SdramTiming.ExitSelfRefreshDelay = 7;
  SdramTiming.SelfRefreshTime = 4;
  SdramTiming.RowCycleDelay = 7;
  SdramTiming.WriteRecoveryTime = 3;
  SdramTiming.RPDelay = 2;
  SdramTiming.RCDDelay = 2;

  if (HAL_SDRAM_Init(&hsdram2, &SdramTiming) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FMC_Init 2 */
  BSP_SDRAM_Initialization_Sequence(&hsdram2);
  /* USER CODE END FMC_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOJ_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(DCMI_PWR_GPIO_Port, DCMI_PWR_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : DCMI_PWR_Pin */
  GPIO_InitStruct.Pin = DCMI_PWR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DCMI_PWR_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void BSP_SDRAM_Initialization_Sequence(SDRAM_HandleTypeDef *hsdram) {
    FMC_SDRAM_CommandTypeDef Command = {0};

    // 1. Enable clock to SDRAM
    Command.CommandMode            = FMC_SDRAM_CMD_CLK_ENABLE;
    Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber      = 1;
    Command.ModeRegisterDefinition = 0;
    HAL_SDRAM_SendCommand(hsdram, &Command, HAL_MAX_DELAY);

    // 2. Wait at least 100 us
    HAL_Delay(1);

    // 3. Precharge all banks
    Command.CommandMode            = FMC_SDRAM_CMD_PALL;
    Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber      = 1;
    Command.ModeRegisterDefinition = 0;
    HAL_SDRAM_SendCommand(hsdram, &Command, HAL_MAX_DELAY);

    // 4. Auto-refresh (8 cycles)
    Command.CommandMode            = FMC_SDRAM_CMD_AUTOREFRESH_MODE;
    Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber      = 8;
    Command.ModeRegisterDefinition = 0;
    HAL_SDRAM_SendCommand(hsdram, &Command, HAL_MAX_DELAY);

    // 5. Program Mode Register
    uint32_t tmpmrd = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_1 |
                      SDRAM_MODEREG_BURST_TYPE_SEQ |
                      SDRAM_MODEREG_CAS_LATENCY_3 |
                      SDRAM_MODEREG_OPERATING_MODE_STD |
                      SDRAM_MODEREG_WRITEBURST_SINGLE;

    Command.CommandMode            = FMC_SDRAM_CMD_LOAD_MODE;
    Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber      = 1;
    Command.ModeRegisterDefinition = tmpmrd;
    HAL_SDRAM_SendCommand(hsdram, &Command, HAL_MAX_DELAY);

    // 6. Set Refresh Rate Counter: (64ms / 4096 rows) * 100MHz - 20 = 1542
    HAL_SDRAM_ProgramRefreshRate(hsdram, 1542);
}

uint8_t Test_SDRAM(void) {
    volatile uint32_t *sdram = (volatile uint32_t *)SDRAM_BASE_ADDR;

    // 1. Write an address-dependent pattern (catches stuck address & data pins)
    for (uint32_t i = 0; i < TEST_WORDS; i++) {
        sdram[i] = 0xA5A50000UL ^ i;
    }

    // 2. Read back and verify every word
    for (uint32_t i = 0; i < TEST_WORDS; i++) {
        uint32_t expected = 0xA5A50000UL ^ i;
        if (sdram[i] != expected) {
            return 0; // Failed at index i
        }
    }

    // 3. Clear the tested region to 0
    for (uint32_t i = 0; i < TEST_WORDS; i++) {
        sdram[i] = 0xFFFFFFFFUL;
    }

    return 1; // Passed
}

static int32_t ADV7180_Write(uint8_t reg, uint8_t val)
{
    return BSP_I2C4_WriteReg(ADV7180_I2C_ADDR, reg, &val, 1);
}

int32_t ADV7180_Init(uint8_t free_run_test)
{
    uint8_t chip_id = 0;

    // 1. Verify I2C communication by reading IDENT register (0x11)
    if (BSP_I2C4_ReadReg(ADV7180_I2C_ADDR, 0x11, &chip_id, 1) != BSP_ERROR_NONE) {
        return BSP_ERROR_PERIPH_FAILURE;
    }

    // 2. Software reset the ADV7180 and wait 10 ms
    ADV7180_Write(0x0F, 0x80);
    HAL_Delay(10);

    // 3. ADI recommended NTSC CVBS on AIN1 + 8-bit ITU-R BT.656 init script
    ADV7180_Write(0x0F, 0x00); // Exit power-down mode (normal operation)
    ADV7180_Write(0x00, 0x00); // Input Control: CVBS on AIN1, autodetect video standard
    ADV7180_Write(0x03, 0x0C); // Output Control: Enable P0-P7 pixel output & LLC clock
    ADV7180_Write(0x04, 0x57); // Standard BT.656 output enable (changed from 0x56)
    ADV7180_Write(0x17, 0x41); // Shaping Filter Control 1: Select SH1
    ADV7180_Write(0x1D, 0x47); // Enable 28.63636 MHz crystal clock output/oscillator
    ADV7180_Write(0x27, 0xD8); // SWPC = 1: Swap Y and Cb/Cr bytes to match STM32 DMA2D
    ADV7180_Write(0x31, 0x12); // NEWAV_MODE = 1: Standard ITU-R BT.656 SAV/EAV codes (changed from 0x02)
    ADV7180_Write(0x3A, 0x17); // Set latch clock settings to 010b, power down ADC3
    ADV7180_Write(0x3B, 0x81); // Enable internal Bias
    ADV7180_Write(0x3D, 0xA2); // MWE Enable Manual Window, Color Kill Threshold to 2
    ADV7180_Write(0x3E, 0x6A); // BLM optimization
    ADV7180_Write(0x3F, 0xA0); // BGB
    ADV7180_Write(0x86, 0x0B); // Enable stdi_line_count_mode
    ADV7180_Write(0xF3, 0x01); // Enable Anti-Alias Filter on ADC 0
    ADV7180_Write(0xF9, 0x03); // Set max vco_range

    // 4. Hidden ADI register space writes (required for ADC bias stability)
    ADV7180_Write(0x0E, 0x80); // Enter ADI hidden register map
    ADV7180_Write(0x52, 0x46);
    ADV7180_Write(0x54, 0x80);
    ADV7180_Write(0x7F, 0xFF);
    ADV7180_Write(0x81, 0x30);
    ADV7180_Write(0x90, 0xC9);
    ADV7180_Write(0x91, 0x40);
    ADV7180_Write(0x92, 0x3C);
    ADV7180_Write(0x93, 0xCA);
    ADV7180_Write(0x94, 0xD5);
    ADV7180_Write(0xB1, 0xFF);
    ADV7180_Write(0xB6, 0x08);
    ADV7180_Write(0xC0, 0x9A);
    ADV7180_Write(0xCF, 0x50);
    ADV7180_Write(0xD0, 0x4E);
    ADV7180_Write(0xD1, 0xB9);
    ADV7180_Write(0xD6, 0xDD);
    ADV7180_Write(0xD7, 0xE2);
    ADV7180_Write(0xE5, 0x51);
    ADV7180_Write(0x0E, 0x00); // Exit ADI hidden register map

    // 5. Free-Run Test Pattern (1 = internal color bars, 0 = live AIN1 video)
    if (free_run_test) {
        ADV7180_Write(0x0C, 0x37); // Force free-run mode (DEF_VAL_EN = 1)
        ADV7180_Write(0x14, 0x11); // Free-run pattern: 0x11 = Color Bars
    } else {
        ADV7180_Write(0x0C, 0x36); // Normal auto-detect mode (DEF_VAL_EN = 0)
    }

    return BSP_ERROR_NONE;
}

static inline uint8_t clamp8(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

static inline uint32_t yuv2argb(int y, int cb, int cr) {
  int c = (y - 16) * 298, d = cb - 128, e = cr - 128;
  return 0xFF000000u
       | (uint32_t)clamp8((c + 409*e + 128) >> 8) << 16
       | (uint32_t)clamp8((c - 100*d - 208*e + 128) >> 8) << 8
       |           clamp8((c + 516*d + 128) >> 8);
}

static void ConvertFrame(void) {
  const uint32_t *src = (const uint32_t *)DCMI_CAPTURE_ADDR;
  uint32_t *dst = (uint32_t *)0xD0000000;
  for (int row = 0; row < 240; row++) {
    uint32_t *d = dst + row * 800;
    for (int x = 0; x < 360; x++) {
      uint32_t w = *src++;                       // bytes: Cb Y0 Cr Y1
      int cb = w & 0xFF, y0 = (w >> 8) & 0xFF, cr = (w >> 16) & 0xFF, y1 = w >> 24;
      *d++ = yuv2argb(y0, cb, cr);
      *d++ = yuv2argb(y1, cb, cr);
    }
  }
}

void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *h) { frame_ready = 1; }
/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.BaseAddress = 0xD0000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_32MB;
  MPU_InitStruct.SubRegionDisable = 0x0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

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
	    BSP_LED_On(LED2);

  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
