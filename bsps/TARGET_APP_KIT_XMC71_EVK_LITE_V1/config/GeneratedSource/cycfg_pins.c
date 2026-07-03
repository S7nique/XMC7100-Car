/*******************************************************************************
* File Name: cycfg_pins.c
*
* Description:
* Pin configuration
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

#include "cycfg_pins.h"

const cy_stc_gpio_pin_config_t RX_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = RX_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t RX_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = RX_PORT_NUM,
        .channel_num = RX_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t TX_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = TX_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t TX_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = TX_PORT_NUM,
        .channel_num = TX_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t LED_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = LED_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t LED_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = LED_PORT_NUM,
        .channel_num = LED_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_POT_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_ANALOG,
    .hsiom = CYBSP_POT_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_POT_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_POT_PORT_NUM,
        .channel_num = CYBSP_POT_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t SDA_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_OD_DRIVESLOW,
    .hsiom = SDA_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t SDA_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = SDA_PORT_NUM,
        .channel_num = SDA_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t SCL_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_OD_DRIVESLOW,
    .hsiom = SCL_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t SCL_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = SCL_PORT_NUM,
        .channel_num = SCL_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t PWM3_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = PWM3_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t PWM3_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = PWM3_PORT_NUM,
        .channel_num = PWM3_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t PWM4_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = PWM4_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t PWM4_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = PWM4_PORT_NUM,
        .channel_num = PWM4_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t M2B_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = M2B_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t M2B_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = M2B_PORT_NUM,
        .channel_num = M2B_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t M2A_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = M2A_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t M2A_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = M2A_PORT_NUM,
        .channel_num = M2A_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t Con_TX_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = Con_TX_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t Con_TX_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = Con_TX_PORT_NUM,
        .channel_num = Con_TX_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t Con_RX_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = Con_RX_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t Con_RX_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = Con_RX_PORT_NUM,
        .channel_num = Con_RX_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_ECO_IN_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_ANALOG,
    .hsiom = CYBSP_ECO_IN_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_ECO_IN_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_ECO_IN_PORT_NUM,
        .channel_num = CYBSP_ECO_IN_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_ECO_OUT_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_ANALOG,
    .hsiom = CYBSP_ECO_OUT_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_ECO_OUT_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_ECO_OUT_PORT_NUM,
        .channel_num = CYBSP_ECO_OUT_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_SWO_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = CYBSP_SWO_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_SWO_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_SWO_PORT_NUM,
        .channel_num = CYBSP_SWO_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_SWDCK_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_PULLDOWN,
    .hsiom = CYBSP_SWDCK_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_SWDCK_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_SWDCK_PORT_NUM,
        .channel_num = CYBSP_SWDCK_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_SWDIO_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_PULLUP,
    .hsiom = CYBSP_SWDIO_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_SWDIO_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_SWDIO_PORT_NUM,
        .channel_num = CYBSP_SWDIO_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t CYBSP_FLASH_RST_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = CYBSP_FLASH_RST_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t CYBSP_FLASH_RST_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = CYBSP_FLASH_RST_PORT_NUM,
        .channel_num = CYBSP_FLASH_RST_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t M1B_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = M1B_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t M1B_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = M1B_PORT_NUM,
        .channel_num = M1B_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t M1A_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_HIGHZ,
    .hsiom = M1A_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t M1A_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = M1A_PORT_NUM,
        .channel_num = M1A_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t PWM1_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = PWM1_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t PWM1_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = PWM1_PORT_NUM,
        .channel_num = PWM1_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
const cy_stc_gpio_pin_config_t PWM2_config = 
{
    .outVal = 1,
    .driveMode = CY_GPIO_DM_STRONG_IN_OFF,
    .hsiom = PWM2_HSIOM,
    .intEdge = CY_GPIO_INTR_DISABLE,
    .intMask = 0UL,
    .vtrip = CY_GPIO_VTRIP_CMOS,
    .slewRate = CY_GPIO_SLEW_FAST,
    .driveSel = CY_GPIO_DRIVE_1_2,
    .vregEn = 0UL,
    .ibufMode = 0UL,
    .vtripSel = 0UL,
    .vrefSel = 0UL,
    .vohSel = 0UL,
};
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    const cyhal_resource_inst_t PWM2_obj = 
    {
        .type = CYHAL_RSC_GPIO,
        .block_num = PWM2_PORT_NUM,
        .channel_num = PWM2_PIN,
    };
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)


void init_cycfg_pins(void)
{
    Cy_GPIO_Pin_Init(RX_PORT, RX_PIN, &RX_config);
    Cy_GPIO_Pin_Init(TX_PORT, TX_PIN, &TX_config);
    Cy_GPIO_Pin_Init(LED_PORT, LED_PIN, &LED_config);
    Cy_GPIO_Pin_Init(CYBSP_POT_PORT, CYBSP_POT_PIN, &CYBSP_POT_config);
    Cy_GPIO_Pin_Init(SDA_PORT, SDA_PIN, &SDA_config);
    Cy_GPIO_Pin_Init(SCL_PORT, SCL_PIN, &SCL_config);
    Cy_GPIO_Pin_Init(PWM3_PORT, PWM3_PIN, &PWM3_config);
    Cy_GPIO_Pin_Init(PWM4_PORT, PWM4_PIN, &PWM4_config);
    Cy_GPIO_Pin_Init(M2B_PORT, M2B_PIN, &M2B_config);
    Cy_GPIO_Pin_Init(M2A_PORT, M2A_PIN, &M2A_config);
    Cy_GPIO_Pin_Init(Con_TX_PORT, Con_TX_PIN, &Con_TX_config);
    Cy_GPIO_Pin_Init(Con_RX_PORT, Con_RX_PIN, &Con_RX_config);
    Cy_GPIO_Pin_Init(CYBSP_SWO_PORT, CYBSP_SWO_PIN, &CYBSP_SWO_config);
    Cy_GPIO_Pin_Init(CYBSP_SWDCK_PORT, CYBSP_SWDCK_PIN, &CYBSP_SWDCK_config);
    Cy_GPIO_Pin_Init(CYBSP_SWDIO_PORT, CYBSP_SWDIO_PIN, &CYBSP_SWDIO_config);
    Cy_GPIO_Pin_Init(CYBSP_FLASH_RST_PORT, CYBSP_FLASH_RST_PIN, &CYBSP_FLASH_RST_config);
    Cy_GPIO_Pin_Init(M1B_PORT, M1B_PIN, &M1B_config);
    Cy_GPIO_Pin_Init(M1A_PORT, M1A_PIN, &M1A_config);
    Cy_GPIO_Pin_Init(PWM1_PORT, PWM1_PIN, &PWM1_config);
    Cy_GPIO_Pin_Init(PWM2_PORT, PWM2_PIN, &PWM2_config);
}

void reserve_cycfg_pins(void)
{
#if defined (CY_USING_HAL)
    cyhal_hwmgr_reserve(&RX_obj);
    cyhal_hwmgr_reserve(&TX_obj);
    cyhal_hwmgr_reserve(&LED_obj);
    cyhal_hwmgr_reserve(&CYBSP_POT_obj);
    cyhal_hwmgr_reserve(&SDA_obj);
    cyhal_hwmgr_reserve(&SCL_obj);
    cyhal_hwmgr_reserve(&PWM3_obj);
    cyhal_hwmgr_reserve(&PWM4_obj);
    cyhal_hwmgr_reserve(&M2B_obj);
    cyhal_hwmgr_reserve(&M2A_obj);
    cyhal_hwmgr_reserve(&Con_TX_obj);
    cyhal_hwmgr_reserve(&Con_RX_obj);
    cyhal_hwmgr_reserve(&CYBSP_ECO_IN_obj);
    cyhal_hwmgr_reserve(&CYBSP_ECO_OUT_obj);
    cyhal_hwmgr_reserve(&CYBSP_SWO_obj);
    cyhal_hwmgr_reserve(&CYBSP_SWDCK_obj);
    cyhal_hwmgr_reserve(&CYBSP_SWDIO_obj);
    cyhal_hwmgr_reserve(&CYBSP_FLASH_RST_obj);
    cyhal_hwmgr_reserve(&M1B_obj);
    cyhal_hwmgr_reserve(&M1A_obj);
    cyhal_hwmgr_reserve(&PWM1_obj);
    cyhal_hwmgr_reserve(&PWM2_obj);
#endif //defined (CY_USING_HAL)
}
