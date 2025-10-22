/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dfsdm.c
  * @brief   This file provides code for the configuration
  *          of the DFSDM instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "dfsdm.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

DFSDM_Filter_HandleTypeDef hdfsdm2_filter0;
DFSDM_Channel_HandleTypeDef hdfsdm2_channel0;
DMA_HandleTypeDef hdma_dfsdm2_flt0;

/* DFSDM2 init function */
void MX_DFSDM2_Init(void)
{

  /* USER CODE BEGIN DFSDM2_Init 0 */

  /* USER CODE END DFSDM2_Init 0 */

  /* USER CODE BEGIN DFSDM2_Init 1 */

  /* USER CODE END DFSDM2_Init 1 */
  hdfsdm2_filter0.Instance = DFSDM2_Filter0;
  hdfsdm2_filter0.Init.RegularParam.Trigger = DFSDM_FILTER_SW_TRIGGER;
  hdfsdm2_filter0.Init.RegularParam.FastMode = DISABLE;
  hdfsdm2_filter0.Init.RegularParam.DmaMode = ENABLE;
  hdfsdm2_filter0.Init.FilterParam.SincOrder = DFSDM_FILTER_SINC3_ORDER;
  hdfsdm2_filter0.Init.FilterParam.Oversampling = 32;
  hdfsdm2_filter0.Init.FilterParam.IntOversampling = 1;
  if (HAL_DFSDM_FilterInit(&hdfsdm2_filter0) != HAL_OK)
  {
    Error_Handler();
  }
  hdfsdm2_channel0.Instance = DFSDM2_Channel0;
  hdfsdm2_channel0.Init.OutputClock.Activation = ENABLE;
  hdfsdm2_channel0.Init.OutputClock.Selection = DFSDM_CHANNEL_OUTPUT_CLOCK_SYSTEM;
  hdfsdm2_channel0.Init.OutputClock.Divider = 5;
  hdfsdm2_channel0.Init.Input.Multiplexer = DFSDM_CHANNEL_EXTERNAL_INPUTS;
  hdfsdm2_channel0.Init.Input.DataPacking = DFSDM_CHANNEL_STANDARD_MODE;
  hdfsdm2_channel0.Init.Input.Pins = DFSDM_CHANNEL_FOLLOWING_CHANNEL_PINS;
  hdfsdm2_channel0.Init.SerialInterface.Type = DFSDM_CHANNEL_SPI_RISING;
  hdfsdm2_channel0.Init.SerialInterface.SpiClock = DFSDM_CHANNEL_SPI_CLOCK_INTERNAL;
  hdfsdm2_channel0.Init.Awd.FilterOrder = DFSDM_CHANNEL_SINC3_ORDER;
  hdfsdm2_channel0.Init.Awd.Oversampling = 10;
  hdfsdm2_channel0.Init.Offset = 0;
  hdfsdm2_channel0.Init.RightBitShift = 0x00;
  if (HAL_DFSDM_ChannelInit(&hdfsdm2_channel0) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DFSDM_FilterConfigRegChannel(&hdfsdm2_filter0, DFSDM_CHANNEL_0, DFSDM_CONTINUOUS_CONV_ON) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DFSDM2_Init 2 */

  /* USER CODE END DFSDM2_Init 2 */

}

static uint32_t HAL_RCC_DFSDM2_CLK_ENABLED=0;

static uint32_t DFSDM2_Init = 0;

void HAL_DFSDM_FilterMspInit(DFSDM_Filter_HandleTypeDef* dfsdm_filterHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(!(IS_DFSDM1_FILTER_INSTANCE(dfsdm_filterHandle->Instance))&&(DFSDM2_Init == 0))
  {
  /* USER CODE BEGIN DFSDM2_MspInit 0 */

  /* USER CODE END DFSDM2_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_DFSDM2;
    PeriphClkInitStruct.Dfsdm2ClockSelection = RCC_DFSDM2CLKSOURCE_APB2;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* DFSDM2 clock enable */
    HAL_RCC_DFSDM2_CLK_ENABLED++;
    if(HAL_RCC_DFSDM2_CLK_ENABLED==1){
      __HAL_RCC_DFSDM2_CLK_ENABLE();
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**DFSDM2 GPIO Configuration
    PA7     ------> DFSDM2_DATIN1
    PB10     ------> DFSDM2_CKOUT
    */
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_DFSDM2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF10_DFSDM2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN DFSDM2_MspInit 1 */

  /* USER CODE END DFSDM2_MspInit 1 */
  DFSDM2_Init++;
  }

    /* DFSDM2 DMA Init */
    /* DFSDM2_FLT0 Init */
  if(dfsdm_filterHandle->Instance == DFSDM2_Filter0){
    hdma_dfsdm2_flt0.Instance = DMA2_Stream0;
    hdma_dfsdm2_flt0.Init.Channel = DMA_CHANNEL_8;
    hdma_dfsdm2_flt0.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_dfsdm2_flt0.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_dfsdm2_flt0.Init.MemInc = DMA_MINC_ENABLE;
    hdma_dfsdm2_flt0.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    hdma_dfsdm2_flt0.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
    hdma_dfsdm2_flt0.Init.Mode = DMA_CIRCULAR;
    hdma_dfsdm2_flt0.Init.Priority = DMA_PRIORITY_LOW;
    hdma_dfsdm2_flt0.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_dfsdm2_flt0) != HAL_OK)
    {
      Error_Handler();
    }

    /* Several peripheral DMA handle pointers point to the same DMA handle.
     Be aware that there is only one stream to perform all the requested DMAs. */
    __HAL_LINKDMA(dfsdm_filterHandle,hdmaInj,hdma_dfsdm2_flt0);
    __HAL_LINKDMA(dfsdm_filterHandle,hdmaReg,hdma_dfsdm2_flt0);
  }

}

void HAL_DFSDM_ChannelMspInit(DFSDM_Channel_HandleTypeDef* dfsdm_channelHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(!(IS_DFSDM1_CHANNEL_INSTANCE(dfsdm_channelHandle->Instance))&&(DFSDM2_Init == 0))
  {
  /* USER CODE BEGIN DFSDM2_MspInit 0 */

  /* USER CODE END DFSDM2_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_DFSDM2;
    PeriphClkInitStruct.Dfsdm2ClockSelection = RCC_DFSDM2CLKSOURCE_APB2;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* DFSDM2 clock enable */
    HAL_RCC_DFSDM2_CLK_ENABLED++;
    if(HAL_RCC_DFSDM2_CLK_ENABLED==1){
      __HAL_RCC_DFSDM2_CLK_ENABLE();
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**DFSDM2 GPIO Configuration
    PA7     ------> DFSDM2_DATIN1
    PB10     ------> DFSDM2_CKOUT
    */
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_DFSDM2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF10_DFSDM2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* DFSDM2 interrupt Init */
    HAL_NVIC_SetPriority(DFSDM2_FLT0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DFSDM2_FLT0_IRQn);
  /* USER CODE BEGIN DFSDM2_MspInit 1 */

  /* USER CODE END DFSDM2_MspInit 1 */
  DFSDM2_Init++;
  }
}

void HAL_DFSDM_FilterMspDeInit(DFSDM_Filter_HandleTypeDef* dfsdm_filterHandle)
{

  if(!(IS_DFSDM1_FILTER_INSTANCE(dfsdm_filterHandle->Instance)))
  {
    DFSDM2_Init-- ;
    if((DFSDM2_Init == 0))
    {
  /* USER CODE BEGIN DFSDM2_MspDeInit 0 */

  /* USER CODE END DFSDM2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_DFSDM2_CLK_DISABLE();

    /**DFSDM2 GPIO Configuration
    PA7     ------> DFSDM2_DATIN1
    PB10     ------> DFSDM2_CKOUT
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_7);

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10);

    /* DFSDM2 DMA DeInit */
    HAL_DMA_DeInit(dfsdm_filterHandle->hdmaInj);
    HAL_DMA_DeInit(dfsdm_filterHandle->hdmaReg);

  /* USER CODE BEGIN DFSDM2_MspDeInit 1 */

  /* USER CODE END DFSDM2_MspDeInit 1 */
    }
  }
}

void HAL_DFSDM_ChannelMspDeInit(DFSDM_Channel_HandleTypeDef* dfsdm_channelHandle)
{

  if(!(IS_DFSDM1_CHANNEL_INSTANCE(dfsdm_channelHandle->Instance)))
  {
    DFSDM2_Init-- ;
    if((DFSDM2_Init == 0))
    {
  /* USER CODE BEGIN DFSDM2_MspDeInit 0 */

  /* USER CODE END DFSDM2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_DFSDM2_CLK_DISABLE();

    /**DFSDM2 GPIO Configuration
    PA7     ------> DFSDM2_DATIN1
    PB10     ------> DFSDM2_CKOUT
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_7);

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10);

    /* DFSDM2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(DFSDM2_FLT0_IRQn);
  /* USER CODE BEGIN DFSDM2_MspDeInit 1 */

  /* USER CODE END DFSDM2_MspDeInit 1 */
    }
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
