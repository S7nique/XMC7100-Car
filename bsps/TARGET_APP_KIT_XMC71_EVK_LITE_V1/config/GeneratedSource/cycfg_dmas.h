/*******************************************************************************
* File Name: cycfg_dmas.h
*
* Description:
* DMA configuration
* This file was automatically generated and should not be modified.
* Configurator Backend 3.10.0
* device-db 4.21.0.7643
* mtb-pdl-cat1 3.15.1.40763
*
********************************************************************************
* Copyright 2025 Cypress Semiconductor Corporation (an Infineon company) or
* an affiliate of Cypress Semiconductor Corporation.
* SPDX-License-Identifier: Apache-2.0
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
********************************************************************************/

#if !defined(CYCFG_DMAS_H)
#define CYCFG_DMAS_H

#include "cycfg_notices.h"
#include "cy_dma.h"
#if defined (CY_USING_HAL)
    #include "cyhal_hwmgr.h"
#endif //defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
    #include "cyhal_dma.h"
#endif //defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)

#if defined(__cplusplus)
extern "C" {
#endif

#define TxDma_ENABLED 1U
#define TxDma_HW DW1
#define TxDma_CHANNEL 16U
#define TxDma_IRQ cpuss_interrupts_dw1_16_IRQn
#define RxDma_ENABLED 1U
#define RxDma_HW DW1
#define RxDma_CHANNEL 17U
#define RxDma_IRQ cpuss_interrupts_dw1_17_IRQn
#define ConTxDma_ENABLED 1U
#define ConTxDma_HW DW1
#define ConTxDma_CHANNEL 20U
#define ConTxDma_IRQ cpuss_interrupts_dw1_20_IRQn
#define ConRxDma_ENABLED 1U
#define ConRxDma_HW DW1
#define ConRxDma_CHANNEL 21U
#define ConRxDma_IRQ cpuss_interrupts_dw1_21_IRQn

extern const cy_stc_dma_descriptor_config_t TxDma_Descriptor_0_config;
extern const cy_stc_dma_descriptor_config_t TxDma_Descriptor_1_config;
extern const cy_stc_dma_descriptor_config_t TxDma_Descriptor_2_config;
extern const cy_stc_dma_descriptor_config_t TxDma_Descriptor_3_config;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t TxDma_Descriptor_0;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t TxDma_Descriptor_1;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t TxDma_Descriptor_2;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t TxDma_Descriptor_3;
extern const cy_stc_dma_channel_config_t TxDma_channelConfig;
extern const cy_stc_dma_crc_config_t TxDma_crcConfig;
#if defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t TxDma_obj;
    extern const cyhal_dma_configurator_t TxDma_hal_config;
#endif //defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
extern const cy_stc_dma_descriptor_config_t RxDma_Descriptor_0_config;
extern const cy_stc_dma_descriptor_config_t RxDma_Descriptor_1_config;
extern const cy_stc_dma_descriptor_config_t RxDma_Descriptor_2_config;
extern const cy_stc_dma_descriptor_config_t RxDma_Descriptor_3_config;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t RxDma_Descriptor_0;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t RxDma_Descriptor_1;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t RxDma_Descriptor_2;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t RxDma_Descriptor_3;
extern const cy_stc_dma_channel_config_t RxDma_channelConfig;
extern const cy_stc_dma_crc_config_t RxDma_crcConfig;
#if defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t RxDma_obj;
    extern const cyhal_dma_configurator_t RxDma_hal_config;
#endif //defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
extern const cy_stc_dma_descriptor_config_t ConTxDma_Descriptor_0_config;
extern const cy_stc_dma_descriptor_config_t ConTxDma_Descriptor_1_config;
extern const cy_stc_dma_descriptor_config_t ConTxDma_Descriptor_2_config;
extern const cy_stc_dma_descriptor_config_t ConTxDma_Descriptor_3_config;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConTxDma_Descriptor_0;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConTxDma_Descriptor_1;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConTxDma_Descriptor_2;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConTxDma_Descriptor_3;
extern const cy_stc_dma_channel_config_t ConTxDma_channelConfig;
extern const cy_stc_dma_crc_config_t ConTxDma_crcConfig;
#if defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t ConTxDma_obj;
    extern const cyhal_dma_configurator_t ConTxDma_hal_config;
#endif //defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
extern const cy_stc_dma_descriptor_config_t ConRxDma_Descriptor_0_config;
extern const cy_stc_dma_descriptor_config_t ConRxDma_Descriptor_1_config;
extern const cy_stc_dma_descriptor_config_t ConRxDma_Descriptor_2_config;
extern const cy_stc_dma_descriptor_config_t ConRxDma_Descriptor_3_config;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConRxDma_Descriptor_0;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConRxDma_Descriptor_1;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConRxDma_Descriptor_2;
extern CY_ALIGN(32) cy_stc_dma_descriptor_t ConRxDma_Descriptor_3;
extern const cy_stc_dma_channel_config_t ConRxDma_channelConfig;
extern const cy_stc_dma_crc_config_t ConRxDma_crcConfig;
#if defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t ConRxDma_obj;
    extern const cyhal_dma_configurator_t ConRxDma_hal_config;
#endif //defined (CY_USING_HAL) || defined (CY_USING_HAL_LITE)

void reserve_cycfg_dmas(void);

#if defined(__cplusplus)
}
#endif


#endif /* CYCFG_DMAS_H */
