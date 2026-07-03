/*******************************************************************************
* File Name: cycfg_peripherals.c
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

#include "cycfg_peripherals.h"

#define tcpwm_0_group_0_cnt_21_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_24_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_25_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_31_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_51_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_52_INPUT_DISABLED 0x7U
#define tcpwm_0_group_0_cnt_53_INPUT_DISABLED 0x7U

cy_stc_evtgen_config_t evtgen_0_config = 
{
    .frequencyRef = 100000000,
    .frequencyLf = 32768,
    .frequencyTick = 1000000,
    .ratioControlMode = CY_EVTGEN_RATIO_CONTROL_SW,
    .ratioValueDynamicMode = CY_EVTGEN_RATIO_DYNAMIC_MODE1,
};
const cy_stc_scb_uart_config_t KIT_UART_config = 
{
    .uartMode = CY_SCB_UART_STANDARD,
    .enableMutliProcessorMode = false,
    .smartCardRetryOnNack = false,
    .irdaInvertRx = false,
    .irdaEnableLowPowerReceiver = false,
    .oversample = 8,
    .enableMsbFirst = false,
    .dataWidth = 8UL,
    .parity = CY_SCB_UART_PARITY_NONE,
    .stopBits = CY_SCB_UART_STOP_BITS_1,
    .enableInputFilter = false,
    .breakWidth = 11UL,
    .dropOnFrameError = false,
    .dropOnParityError = false,
    .breaklevel = false,
    .receiverAddress = 0x0UL,
    .receiverAddressMask = 0x0UL,
    .acceptAddrInFifo = false,
    .enableCts = false,
    .ctsPolarity = CY_SCB_UART_ACTIVE_LOW,
    .rtsRxFifoLevel = 0UL,
    .rtsPolarity = CY_SCB_UART_ACTIVE_LOW,
    .rxFifoTriggerLevel = 0UL,
    .rxFifoIntEnableMask = 0UL,
    .txFifoTriggerLevel = 63UL,
    .txFifoIntEnableMask = 0UL,
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t KIT_UART_obj = 
    {
        .type = CYHAL_RSC_SCB,
        .block_num = 0U,
        .channel_num = 0U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t KIT_UART_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_16BIT,
        .channel = 0,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_uart_configurator_t KIT_UART_hal_config = 
    {
        .resource = &KIT_UART_obj,
        .config = &KIT_UART_config,
        .clock = &KIT_UART_clock,
    #if defined (CY_USING_HAL)
        .gpios = {.pin_tx = P0_1, .pin_rts = NC, .pin_cts = NC},
    #endif //defined (CY_USING_HAL)
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_scb_i2c_config_t scb_1_config = 
{
    .i2cMode = CY_SCB_I2C_MASTER,
    .useRxFifo = true,
    .useTxFifo = true,
    .slaveAddress = 0U,
    .slaveAddressMask = 0U,
    .acceptAddrInFifo = false,
    .ackGeneralAddr = false,
    .enableWakeFromSleep = false,
    .enableDigitalFilter = false,
    .lowPhaseDutyCycle = 16,
    .highPhaseDutyCycle = 16,
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t scb_1_obj = 
    {
        .type = CYHAL_RSC_SCB,
        .block_num = 1U,
        .channel_num = 0U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t scb_1_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 9,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_i2c_configurator_t scb_1_hal_config = 
    {
        .resource = &scb_1_obj,
        .config = &scb_1_config,
        .clock = &scb_1_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_scb_uart_config_t Con_UART_config = 
{
    .uartMode = CY_SCB_UART_STANDARD,
    .enableMutliProcessorMode = false,
    .smartCardRetryOnNack = false,
    .irdaInvertRx = false,
    .irdaEnableLowPowerReceiver = false,
    .oversample = 8,
    .enableMsbFirst = false,
    .dataWidth = 8UL,
    .parity = CY_SCB_UART_PARITY_NONE,
    .stopBits = CY_SCB_UART_STOP_BITS_1,
    .enableInputFilter = false,
    .breakWidth = 11UL,
    .dropOnFrameError = false,
    .dropOnParityError = false,
    .breaklevel = false,
    .receiverAddress = 0x0UL,
    .receiverAddressMask = 0x0UL,
    .acceptAddrInFifo = false,
    .enableCts = false,
    .ctsPolarity = CY_SCB_UART_ACTIVE_LOW,
    .rtsRxFifoLevel = 0UL,
    .rtsPolarity = CY_SCB_UART_ACTIVE_LOW,
    .rxFifoTriggerLevel = 0UL,
    .rxFifoIntEnableMask = 0UL,
    .txFifoTriggerLevel = 63UL,
    .txFifoIntEnableMask = 0UL,
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t Con_UART_obj = 
    {
        .type = CYHAL_RSC_SCB,
        .block_num = 2U,
        .channel_num = 0U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t Con_UART_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 0,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_uart_configurator_t Con_UART_hal_config = 
    {
        .resource = &Con_UART_obj,
        .config = &Con_UART_config,
        .clock = &Con_UART_clock,
    #if defined (CY_USING_HAL)
        .gpios = {.pin_tx = P19_1, .pin_rts = NC, .pin_cts = NC},
    #endif //defined (CY_USING_HAL)
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_tcpwm_quaddec_config_t tcpwm_0_group_0_cnt_21_config = 
{
    .quadMode = CY_TCPWM_QUADDEC_MODE_RANGE1_CAPT,
    .resolution = CY_TCPWM_QUADDEC_X4,
    .interruptSources = (CY_TCPWM_INT_ON_TC ) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .indexInputMode = tcpwm_0_group_0_cnt_21_INPUT_DISABLED & 0x3U,
    .indexInput = CY_TCPWM_INPUT_0,
    .stopInputMode = tcpwm_0_group_0_cnt_21_INPUT_DISABLED & 0x3U,
    .stopInput = CY_TCPWM_INPUT_0,
    .phiAInput = TCPWM0_GRP0_CNT21_COUNT_VALUE,
    .phiBInput = TCPWM0_GRP0_CNT21_START_VALUE,
    .phiAInputMode = CY_TCPWM_INPUT_LEVEL,
    .phiBInputMode = CY_TCPWM_INPUT_LEVEL,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .captureOnIndex = tcpwm_0_group_0_cnt_21_INPUT_DISABLED & 0x3U,
    .compare0 = 16384,
    .compareBuf0 = 16384,
    .enableCompare0Swap = false,
    .compare1 = 16384,
    .compareBuf1 = 16384,
    .enableCompare1Swap = false,
    .capture0OrIndex1InputMode = tcpwm_0_group_0_cnt_21_INPUT_DISABLED & 0x3U,
    .capture0OrIndex1Input = CY_TCPWM_INPUT_0,
    .period0 = 65535,
    .capture1InputMode = CY_TCPWM_INPUT_RISINGEDGE,
    .capture1Input = TCPWM0_GRP0_CNT21_CAPTURE1_VALUE,
};
#if defined (CY_USING_HAL)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_21_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 21U,
    };
    const cyhal_clock_t tcpwm_0_group_0_cnt_21_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 3,
        .reserved = false,
        .funcs = NULL,
    };
    const cyhal_quaddec_configurator_t tcpwm_0_group_0_cnt_21_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_21_obj,
        .config = &tcpwm_0_group_0_cnt_21_config,
        .clock = &tcpwm_0_group_0_cnt_21_clock,
    };
#endif //defined (CY_USING_HAL)
const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_24_config = 
{
    .pwmMode = CY_TCPWM_PWM_MODE_PWM,
    .clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1,
    .pwmAlignment = CY_TCPWM_PWM_LEFT_ALIGN,
    .deadTimeClocks = 0,
    .runMode = CY_TCPWM_PWM_CONTINUOUS,
    .period0 = 32768,
    .period1 = 32768,
    .enablePeriodSwap = false,
    .compare0 = 16384,
    .compare1 = 16384,
    .enableCompareSwap = false,
    .interruptSources = (CY_TCPWM_INT_ON_TC & 0U) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .invertPWMOut = CY_TCPWM_PWM_INVERT_DISABLE,
    .invertPWMOutN = CY_TCPWM_PWM_INVERT_DISABLE,
    .killMode = CY_TCPWM_PWM_STOP_ON_KILL,
    .swapInputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .swapInput = CY_TCPWM_INPUT_0,
    .reloadInputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .reloadInput = CY_TCPWM_INPUT_0,
    .startInputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .startInput = CY_TCPWM_INPUT_0,
    .killInputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .killInput = CY_TCPWM_INPUT_0,
    .countInputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .countInput = CY_TCPWM_INPUT_1,
    .swapOverflowUnderflow = false,
    .immediateKill = false,
    .tapsEnabled = 45,
    .compare2 = 16384,
    .compare3 = 16384,
    .enableCompare1Swap = false,
    .compare0MatchUp = true,
    .compare0MatchDown = false,
    .compare1MatchUp = true,
    .compare1MatchDown = false,
    .kill1InputMode = tcpwm_0_group_0_cnt_24_INPUT_DISABLED & 0x3U,
    .kill1Input = CY_TCPWM_INPUT_0,
    .pwmOnDisable = CY_TCPWM_PWM_OUTPUT_HIGHZ,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .reloadLineSelect = false,
    .line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .line_out_sel_buff = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .deadTimeClocks_linecompl_out = 0,
#if defined (CY_IP_MXS40TCPWM)
    .hrpwm_enable = false,
    .hrpwm_input_freq = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ,
    .kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW,
    .deadTimeClocksBuff = 0,
    .deadTimeClocksBuff_linecompl_out = 0,
    .buffer_swap_enable = false,
    .glitch_filter_enable = false,
    .gf_depth = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0,
    .dithering_mode = CY_TCPWM_DITHERING_DISABLE,
    .period_dithering_value = 128,
    .duty_dithering_value = 128,
    .limiter = CY_TCPWM_DITHERING_LIMITER_7,
#endif //defined (CY_IP_MXS40TCPWM)
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_24_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 24U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t tcpwm_0_group_0_cnt_24_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 1,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_24_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_24_obj,
        .config = &tcpwm_0_group_0_cnt_24_config,
        .clock = &tcpwm_0_group_0_cnt_24_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_25_config = 
{
    .pwmMode = CY_TCPWM_PWM_MODE_PWM,
    .clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1,
    .pwmAlignment = CY_TCPWM_PWM_LEFT_ALIGN,
    .deadTimeClocks = 0,
    .runMode = CY_TCPWM_PWM_CONTINUOUS,
    .period0 = 32768,
    .period1 = 32768,
    .enablePeriodSwap = false,
    .compare0 = 16384,
    .compare1 = 16384,
    .enableCompareSwap = false,
    .interruptSources = (CY_TCPWM_INT_ON_TC & 0U) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .invertPWMOut = CY_TCPWM_PWM_INVERT_DISABLE,
    .invertPWMOutN = CY_TCPWM_PWM_INVERT_DISABLE,
    .killMode = CY_TCPWM_PWM_STOP_ON_KILL,
    .swapInputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .swapInput = CY_TCPWM_INPUT_0,
    .reloadInputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .reloadInput = CY_TCPWM_INPUT_0,
    .startInputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .startInput = CY_TCPWM_INPUT_0,
    .killInputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .killInput = CY_TCPWM_INPUT_0,
    .countInputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .countInput = CY_TCPWM_INPUT_1,
    .swapOverflowUnderflow = false,
    .immediateKill = false,
    .tapsEnabled = 45,
    .compare2 = 16384,
    .compare3 = 16384,
    .enableCompare1Swap = false,
    .compare0MatchUp = true,
    .compare0MatchDown = false,
    .compare1MatchUp = true,
    .compare1MatchDown = false,
    .kill1InputMode = tcpwm_0_group_0_cnt_25_INPUT_DISABLED & 0x3U,
    .kill1Input = CY_TCPWM_INPUT_0,
    .pwmOnDisable = CY_TCPWM_PWM_OUTPUT_HIGHZ,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .reloadLineSelect = false,
    .line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .line_out_sel_buff = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .deadTimeClocks_linecompl_out = 0,
#if defined (CY_IP_MXS40TCPWM)
    .hrpwm_enable = false,
    .hrpwm_input_freq = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ,
    .kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW,
    .deadTimeClocksBuff = 0,
    .deadTimeClocksBuff_linecompl_out = 0,
    .buffer_swap_enable = false,
    .glitch_filter_enable = false,
    .gf_depth = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0,
    .dithering_mode = CY_TCPWM_DITHERING_DISABLE,
    .period_dithering_value = 128,
    .duty_dithering_value = 128,
    .limiter = CY_TCPWM_DITHERING_LIMITER_7,
#endif //defined (CY_IP_MXS40TCPWM)
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_25_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 25U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t tcpwm_0_group_0_cnt_25_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 1,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_25_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_25_obj,
        .config = &tcpwm_0_group_0_cnt_25_config,
        .clock = &tcpwm_0_group_0_cnt_25_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_31_config = 
{
    .pwmMode = CY_TCPWM_PWM_MODE_PWM,
    .clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1,
    .pwmAlignment = CY_TCPWM_PWM_LEFT_ALIGN,
    .deadTimeClocks = 0,
    .runMode = CY_TCPWM_PWM_CONTINUOUS,
    .period0 = 32768,
    .period1 = 32768,
    .enablePeriodSwap = false,
    .compare0 = 16384,
    .compare1 = 16384,
    .enableCompareSwap = false,
    .interruptSources = (CY_TCPWM_INT_ON_TC & 0U) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .invertPWMOut = CY_TCPWM_PWM_INVERT_DISABLE,
    .invertPWMOutN = CY_TCPWM_PWM_INVERT_DISABLE,
    .killMode = CY_TCPWM_PWM_STOP_ON_KILL,
    .swapInputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .swapInput = CY_TCPWM_INPUT_0,
    .reloadInputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .reloadInput = CY_TCPWM_INPUT_0,
    .startInputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .startInput = CY_TCPWM_INPUT_0,
    .killInputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .killInput = CY_TCPWM_INPUT_0,
    .countInputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .countInput = CY_TCPWM_INPUT_1,
    .swapOverflowUnderflow = false,
    .immediateKill = false,
    .tapsEnabled = 45,
    .compare2 = 16384,
    .compare3 = 16384,
    .enableCompare1Swap = false,
    .compare0MatchUp = true,
    .compare0MatchDown = false,
    .compare1MatchUp = true,
    .compare1MatchDown = false,
    .kill1InputMode = tcpwm_0_group_0_cnt_31_INPUT_DISABLED & 0x3U,
    .kill1Input = CY_TCPWM_INPUT_0,
    .pwmOnDisable = CY_TCPWM_PWM_OUTPUT_HIGHZ,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .reloadLineSelect = false,
    .line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .line_out_sel_buff = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .deadTimeClocks_linecompl_out = 0,
#if defined (CY_IP_MXS40TCPWM)
    .hrpwm_enable = false,
    .hrpwm_input_freq = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ,
    .kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW,
    .deadTimeClocksBuff = 0,
    .deadTimeClocksBuff_linecompl_out = 0,
    .buffer_swap_enable = false,
    .glitch_filter_enable = false,
    .gf_depth = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0,
    .dithering_mode = CY_TCPWM_DITHERING_DISABLE,
    .period_dithering_value = 128,
    .duty_dithering_value = 128,
    .limiter = CY_TCPWM_DITHERING_LIMITER_7,
#endif //defined (CY_IP_MXS40TCPWM)
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_31_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 31U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t tcpwm_0_group_0_cnt_31_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 0,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_31_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_31_obj,
        .config = &tcpwm_0_group_0_cnt_31_config,
        .clock = &tcpwm_0_group_0_cnt_31_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_tcpwm_quaddec_config_t tcpwm_0_group_0_cnt_51_config = 
{
    .quadMode = CY_TCPWM_QUADDEC_MODE_RANGE1_CAPT,
    .resolution = CY_TCPWM_QUADDEC_X4,
    .interruptSources = (CY_TCPWM_INT_ON_TC ) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .indexInputMode = tcpwm_0_group_0_cnt_51_INPUT_DISABLED & 0x3U,
    .indexInput = CY_TCPWM_INPUT_0,
    .stopInputMode = tcpwm_0_group_0_cnt_51_INPUT_DISABLED & 0x3U,
    .stopInput = CY_TCPWM_INPUT_0,
    .phiAInput = TCPWM0_GRP0_CNT51_COUNT_VALUE,
    .phiBInput = TCPWM0_GRP0_CNT51_START_VALUE,
    .phiAInputMode = CY_TCPWM_INPUT_LEVEL,
    .phiBInputMode = CY_TCPWM_INPUT_LEVEL,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .captureOnIndex = tcpwm_0_group_0_cnt_51_INPUT_DISABLED & 0x3U,
    .compare0 = 16384,
    .compareBuf0 = 16384,
    .enableCompare0Swap = false,
    .compare1 = 16384,
    .compareBuf1 = 16384,
    .enableCompare1Swap = false,
    .capture0OrIndex1InputMode = CY_TCPWM_INPUT_RISINGEDGE,
    .capture0OrIndex1Input = TCPWM0_GRP0_CNT51_CAPTURE0_VALUE,
    .period0 = 65535,
    .capture1InputMode = CY_TCPWM_INPUT_RISINGEDGE,
    .capture1Input = TCPWM0_GRP0_CNT51_CAPTURE1_VALUE,
};
#if defined (CY_USING_HAL)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_51_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 51U,
    };
    const cyhal_clock_t tcpwm_0_group_0_cnt_51_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 6,
        .reserved = false,
        .funcs = NULL,
    };
    const cyhal_quaddec_configurator_t tcpwm_0_group_0_cnt_51_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_51_obj,
        .config = &tcpwm_0_group_0_cnt_51_config,
        .clock = &tcpwm_0_group_0_cnt_51_clock,
    };
#endif //defined (CY_USING_HAL)
const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_52_config = 
{
    .pwmMode = CY_TCPWM_PWM_MODE_PWM,
    .clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1,
    .pwmAlignment = CY_TCPWM_PWM_LEFT_ALIGN,
    .deadTimeClocks = 0,
    .runMode = CY_TCPWM_PWM_CONTINUOUS,
    .period0 = 32768,
    .period1 = 32768,
    .enablePeriodSwap = false,
    .compare0 = 16384,
    .compare1 = 16384,
    .enableCompareSwap = false,
    .interruptSources = (CY_TCPWM_INT_ON_TC & 0U) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .invertPWMOut = CY_TCPWM_PWM_INVERT_DISABLE,
    .invertPWMOutN = CY_TCPWM_PWM_INVERT_DISABLE,
    .killMode = CY_TCPWM_PWM_STOP_ON_KILL,
    .swapInputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .swapInput = CY_TCPWM_INPUT_0,
    .reloadInputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .reloadInput = CY_TCPWM_INPUT_0,
    .startInputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .startInput = CY_TCPWM_INPUT_0,
    .killInputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .killInput = CY_TCPWM_INPUT_0,
    .countInputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .countInput = CY_TCPWM_INPUT_1,
    .swapOverflowUnderflow = false,
    .immediateKill = false,
    .tapsEnabled = 45,
    .compare2 = 16384,
    .compare3 = 16384,
    .enableCompare1Swap = false,
    .compare0MatchUp = true,
    .compare0MatchDown = false,
    .compare1MatchUp = true,
    .compare1MatchDown = false,
    .kill1InputMode = tcpwm_0_group_0_cnt_52_INPUT_DISABLED & 0x3U,
    .kill1Input = CY_TCPWM_INPUT_0,
    .pwmOnDisable = CY_TCPWM_PWM_OUTPUT_HIGHZ,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .reloadLineSelect = false,
    .line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .line_out_sel_buff = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .deadTimeClocks_linecompl_out = 0,
#if defined (CY_IP_MXS40TCPWM)
    .hrpwm_enable = false,
    .hrpwm_input_freq = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ,
    .kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW,
    .deadTimeClocksBuff = 0,
    .deadTimeClocksBuff_linecompl_out = 0,
    .buffer_swap_enable = false,
    .glitch_filter_enable = false,
    .gf_depth = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0,
    .dithering_mode = CY_TCPWM_DITHERING_DISABLE,
    .period_dithering_value = 128,
    .duty_dithering_value = 128,
    .limiter = CY_TCPWM_DITHERING_LIMITER_7,
#endif //defined (CY_IP_MXS40TCPWM)
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_52_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 52U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t tcpwm_0_group_0_cnt_52_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 1,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_52_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_52_obj,
        .config = &tcpwm_0_group_0_cnt_52_config,
        .clock = &tcpwm_0_group_0_cnt_52_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
const cy_stc_tcpwm_pwm_config_t tcpwm_0_group_0_cnt_53_config = 
{
    .pwmMode = CY_TCPWM_PWM_MODE_PWM,
    .clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1,
    .pwmAlignment = CY_TCPWM_PWM_LEFT_ALIGN,
    .deadTimeClocks = 0,
    .runMode = CY_TCPWM_PWM_CONTINUOUS,
    .period0 = 32768,
    .period1 = 32768,
    .enablePeriodSwap = false,
    .compare0 = 16384,
    .compare1 = 16384,
    .enableCompareSwap = false,
    .interruptSources = (CY_TCPWM_INT_ON_TC & 0U) | (CY_TCPWM_INT_ON_CC0 & 0U) | (CY_TCPWM_INT_ON_CC1 & 0U),
    .invertPWMOut = CY_TCPWM_PWM_INVERT_DISABLE,
    .invertPWMOutN = CY_TCPWM_PWM_INVERT_DISABLE,
    .killMode = CY_TCPWM_PWM_STOP_ON_KILL,
    .swapInputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .swapInput = CY_TCPWM_INPUT_0,
    .reloadInputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .reloadInput = CY_TCPWM_INPUT_0,
    .startInputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .startInput = CY_TCPWM_INPUT_0,
    .killInputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .killInput = CY_TCPWM_INPUT_0,
    .countInputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .countInput = CY_TCPWM_INPUT_1,
    .swapOverflowUnderflow = false,
    .immediateKill = false,
    .tapsEnabled = 45,
    .compare2 = 16384,
    .compare3 = 16384,
    .enableCompare1Swap = false,
    .compare0MatchUp = true,
    .compare0MatchDown = false,
    .compare1MatchUp = true,
    .compare1MatchDown = false,
    .kill1InputMode = tcpwm_0_group_0_cnt_53_INPUT_DISABLED & 0x3U,
    .kill1Input = CY_TCPWM_INPUT_0,
    .pwmOnDisable = CY_TCPWM_PWM_OUTPUT_HIGHZ,
    .trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED,
    .reloadLineSelect = false,
    .line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .line_out_sel_buff = CY_TCPWM_OUTPUT_PWM_SIGNAL,
    .linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL,
    .deadTimeClocks_linecompl_out = 0,
#if defined (CY_IP_MXS40TCPWM)
    .hrpwm_enable = false,
    .hrpwm_input_freq = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ,
    .kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW,
    .deadTimeClocksBuff = 0,
    .deadTimeClocksBuff_linecompl_out = 0,
    .buffer_swap_enable = false,
    .glitch_filter_enable = false,
    .gf_depth = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0,
    .dithering_mode = CY_TCPWM_DITHERING_DISABLE,
    .period_dithering_value = 128,
    .duty_dithering_value = 128,
    .limiter = CY_TCPWM_DITHERING_LIMITER_7,
#endif //defined (CY_IP_MXS40TCPWM)
};
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_resource_inst_t tcpwm_0_group_0_cnt_53_obj = 
    {
        .type = CYHAL_RSC_TCPWM,
        .block_num = 0U,
        .channel_num = 53U,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
#if defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
    const cyhal_clock_t tcpwm_0_group_0_cnt_53_clock = 
    {
        .block = CYHAL_CLOCK_BLOCK_PERIPHERAL1_8BIT,
        .channel = 1,
    #if defined (CY_USING_HAL)
        .reserved = false,
        .funcs = NULL,
    #endif //defined (CY_USING_HAL)
    };
#endif //defined(CY_USING_HAL_LITE) || defined (CY_USING_HAL)
#if defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)
    const cyhal_pwm_configurator_t tcpwm_0_group_0_cnt_53_hal_config = 
    {
        .resource = &tcpwm_0_group_0_cnt_53_obj,
        .config = &tcpwm_0_group_0_cnt_53_config,
        .clock = &tcpwm_0_group_0_cnt_53_clock,
    };
#endif //defined (CY_USING_HAL) || defined(CY_USING_HAL_LITE)


void init_cycfg_peripherals(void)
{
    Cy_SysClk_PeriPclkAssignDivider(PCLK_SCB0_CLOCK, CY_SYSCLK_DIV_16_BIT, 0U);
    Cy_SysClk_PeriPclkAssignDivider(PCLK_SCB1_CLOCK, CY_SYSCLK_DIV_8_BIT, 9U);
    Cy_SysClk_PeriPclkAssignDivider(PCLK_SCB2_CLOCK, CY_SYSCLK_DIV_8_BIT, 0U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS21, CY_SYSCLK_DIV_8_BIT, 3U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS24, CY_SYSCLK_DIV_8_BIT, 1U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS25, CY_SYSCLK_DIV_8_BIT, 1U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS31, CY_SYSCLK_DIV_8_BIT, 0U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS51, CY_SYSCLK_DIV_8_BIT, 6U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS52, CY_SYSCLK_DIV_8_BIT, 1U);
#if defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_TCPWM0_PERI_NR, CY_MMIO_TCPWM0_GROUP_NR, CY_MMIO_TCPWM0_SLAVE_NR, CY_MMIO_TCPWM0_CLK_HF_NR);
#endif //defined (CY_DEVICE_CONFIGURATOR_IP_ENABLE_FEATURE)
    Cy_SysClk_PeriphAssignDivider(PCLK_TCPWM0_CLOCKS53, CY_SYSCLK_DIV_8_BIT, 1U);
}

void reserve_cycfg_peripherals(void)
{
#if defined (CY_USING_HAL)
    cyhal_hwmgr_reserve(&KIT_UART_obj);
    cyhal_hwmgr_reserve(&scb_1_obj);
    cyhal_hwmgr_reserve(&Con_UART_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_21_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_24_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_25_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_31_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_51_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_52_obj);
    cyhal_hwmgr_reserve(&tcpwm_0_group_0_cnt_53_obj);
#endif //defined (CY_USING_HAL)
}
