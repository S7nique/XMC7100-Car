/*******************************************************************************
* File Name: cycfg_routing.h
*
* Description:
* Establishes all necessary connections between hardware elements.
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

#if !defined(CYCFG_ROUTING_H)
#define CYCFG_ROUTING_H

#if defined(__cplusplus)
extern "C" {
#endif

#include "cycfg_notices.h"

void init_cycfg_routing(void);

#define ioss_0_port_0_pin_0_HSIOM P0_0_SCB0_UART_RX
#define ioss_0_port_0_pin_1_HSIOM P0_1_SCB0_UART_TX
#define ioss_0_port_8_pin_2_HSIOM P8_2_TCPWM0_TR_ONE_CNT_IN63
#define ioss_0_port_8_pin_3_HSIOM P8_3_TCPWM0_TR_ONE_CNT_IN64
#define ioss_0_port_9_pin_0_HSIOM P9_0_TCPWM0_LINE24
#define ioss_0_port_9_pin_1_HSIOM P9_1_TCPWM0_LINE25
#define ioss_0_port_18_pin_1_HSIOM P18_1_SCB1_I2C_SDA
#define ioss_0_port_18_pin_2_HSIOM P18_2_SCB1_I2C_SCL
#define ioss_0_port_18_pin_4_HSIOM P18_4_TCPWM0_LINE53
#define ioss_0_port_18_pin_5_HSIOM P18_5_TCPWM0_LINE52
#define ioss_0_port_18_pin_6_HSIOM P18_6_TCPWM0_TR_ONE_CNT_IN153
#define ioss_0_port_18_pin_7_HSIOM P18_7_TCPWM0_TR_ONE_CNT_IN154
#define ioss_0_port_19_pin_0_HSIOM P19_0_SCB2_UART_RX
#define ioss_0_port_19_pin_1_HSIOM P19_1_SCB2_UART_TX
#define ioss_0_port_21_pin_2_ANALOG P21_2_SRSS_ECO_IN
#define ioss_0_port_21_pin_3_ANALOG P21_3_SRSS_ECO_OUT
#define ioss_0_port_23_pin_4_HSIOM P23_4_CPUSS_SWJ_SWO_TDO
#define ioss_0_port_23_pin_5_HSIOM P23_5_CPUSS_SWJ_SWCLK_TCLK
#define ioss_0_port_23_pin_6_HSIOM P23_6_CPUSS_SWJ_SWDIO_TMS

#define Con_UART_tr_rx_req_0_TRIGGER_IN TRIG_IN_1TO1_2_SCB_RX_TO_PDMA12
#define Con_UART_tr_tx_req_0_TRIGGER_IN TRIG_IN_1TO1_2_SCB_TX_TO_PDMA12
#define ConRxDma_tr_in_0_TRIGGER_OUT TRIG_OUT_1TO1_2_SCB_RX_TO_PDMA12
#define ConTxDma_tr_in_0_TRIGGER_OUT TRIG_OUT_1TO1_2_SCB_TX_TO_PDMA12
#define KIT_UART_tr_rx_req_0_TRIGGER_IN TRIG_IN_1TO1_2_SCB_RX_TO_PDMA10
#define KIT_UART_tr_tx_req_0_TRIGGER_IN TRIG_IN_1TO1_2_SCB_TX_TO_PDMA10
#define RxDma_tr_in_0_TRIGGER_OUT TRIG_OUT_1TO1_2_SCB_RX_TO_PDMA10
#define TxDma_tr_in_0_TRIGGER_OUT TRIG_OUT_1TO1_2_SCB_TX_TO_PDMA10

#define TCPWM0_GRP0_CNT21_CAPTURE1_VALUE 0x3
#define TCPWM0_GRP0_CNT21_COUNT_VALUE 0x3
#define TCPWM0_GRP0_CNT21_START_VALUE 0x2
#define TCPWM0_GRP0_CNT51_CAPTURE0_VALUE 0x2
#define TCPWM0_GRP0_CNT51_CAPTURE1_VALUE 0x3
#define TCPWM0_GRP0_CNT51_COUNT_VALUE 0x3
#define TCPWM0_GRP0_CNT51_START_VALUE 0x2

#if defined(__cplusplus)
}
#endif


#endif /* CYCFG_ROUTING_H */
