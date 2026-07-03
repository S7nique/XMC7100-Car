/*******************************************************************************
* File Name: cycfg_peripherals.h
*
* Description:
* Peripheral Hardware Block configuration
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

#if !defined(CYCFG_PERIPHERALS_H)
#define CYCFG_PERIPHERALS_H

#include "cycfg_notices.h"
#include "cy_evtgen.h"
#include "cy_syslib.h"
#include "cy_scb_uart.h"
#include "cy_sysclk.h"
#if defined (CY_USING_HAL)
    #include "cyhal_hwmgr.h"
    #include "cyhal.h"
#endif //defined (CY_USING_HAL)
#if defined (CY_USING_HAL_LITE)
    #include "cyhal_hw_types.h"
#endif //defined (CY_USING_HAL_LITE)
#include "cy_scb_i2c.h"
#if defined (CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    #include "cycfg_clocks.h"
#endif //defined (CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#include "cy_tcpwm_quaddec.h"
#include "cycfg_routing.h"
#include "cy_tcpwm_pwm.h"

#if defined(__cplusplus)
extern "C" {
#endif

#define evtgen_0_ENABLED 1U
#define evtgen_0_HW EVTGEN0
#define evtgen_0_IRQ evtgen_0_interrupt_IRQn
#define evtgen_0_DPSLP_IRQ evtgen_0_interrupt_dpslp_IRQn
#define KIT_UART_ENABLED 1U
#define KIT_UART_HW SCB0
#define KIT_UART_IRQ scb_0_interrupt_IRQn
#define scb_1_ENABLED 1U
#define scb_1_HW SCB1
#define scb_1_IRQ scb_1_interrupt_IRQn
#define Con_UART_ENABLED 1U
#define Con_UART_HW SCB2
#define Con_UART_IRQ scb_2_interrupt_IRQn
#define tcpwm_0_group_0_cnt_21_ENABLED 1U
#define tcpwm_0_group_0_cnt_21_HW TCPWM0
#define tcpwm_0_group_0_cnt_21_NUM 21UL
#define tcpwm_0_group_0_cnt_21_IRQ tcpwm_0_interrupts_21_IRQn
#define tcpwm_0_group_0_cnt_24_ENABLED 1U
#define tcpwm_0_group_0_cnt_24_HW TCPWM0
#define tcpwm_0_group_0_cnt_24_NUM 24UL
#define tcpwm_0_group_0_cnt_25_ENABLED 1U
#define tcpwm_0_group_0_cnt_25_HW TCPWM0
#define tcpwm_0_group_0_cnt_25_NUM 25UL
#define tcpwm_0_group_0_cnt_31_ENABLED 1U
#define tcpwm_0_group_0_cnt_31_HW TCPWM0
#define tcpwm_0_group_0_cnt_31_NUM 31UL
#define tcpwm_0_group_0_cnt_51_ENABLED 1U
#define tcpwm_0_group_0_cnt_51_HW TCPWM0
#define tcpwm_0_group_0_cnt_51_NUM 51UL
#define tcpwm_0_group_0_cnt_51_IRQ tcpwm_0_interrupts_51_IRQn
#define tcpwm_0_group_0_cnt_52_ENABLED 1U
#define tcpwm_0_group_0_cnt_52_HW TCPWM0
#define tcpwm_0_group_0_cnt_52_NUM 52UL
#define tcpwm_0_group_0_cnt_53_ENABLED 1U
#define tcpwm_0_group_0_cnt_53_HW TCPWM0
#define tcpwm_0_group_0_cnt_53_NUM 53UL

extern cy_stc_evtgen_config_t evtgen_0_config;
extern const cy_stc_scb_uart_config_t KIT_UART_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t KIT_UART_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t KIT_UART_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_uart_configurator_t KIT_UART_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_scb_i2c_config_t scb_1_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t scb_1_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t scb_1_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_i2c_configurator_t scb_1_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_scb_uart_config_t Con_UART_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t Con_UART_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t Con_UART_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_uart_configurator_t Con_UART_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_tcpwm_quaddec_config_t tcpwm_0_group_0_cnt_21_config;
#if defined (CY_USING_HAL)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_21_obj;
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_21_clock;
    extern const cyhal_quaddec_configurator_t tcpwm_0_group_0_cnt_21_hal_config;
#endif //defined (CY_USING_HAL)
extern const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_24_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_24_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_24_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_24_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_25_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_25_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_25_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_25_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_31_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_31_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_31_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_31_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_tcpwm_quaddec_config_t tcpwm_0_group_0_cnt_51_config;
#if defined (CY_USING_HAL)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_51_obj;
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_51_clock;
    extern const cyhal_quaddec_configurator_t tcpwm_0_group_0_cnt_51_hal_config;
#endif //defined (CY_USING_HAL)
extern const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_52_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_52_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_52_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_52_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
extern const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_53_config;
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t tcpwm_0_group_0_cnt_53_obj;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    extern const cyhal_clock_t tcpwm_0_group_0_cnt_53_clock;
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    extern const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_53_hal_config;
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)

void init_cycfg_peripherals(void);
void reserve_cycfg_peripherals(void);

#if defined(__cplusplus)
}
#endif


#endif /* CYCFG_PERIPHERALS_H */
