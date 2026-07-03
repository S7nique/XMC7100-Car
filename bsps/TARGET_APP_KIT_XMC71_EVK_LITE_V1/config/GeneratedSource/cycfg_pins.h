/*******************************************************************************
* File Name: cycfg_pins.h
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

#if !defined(CYCFG_PINS_H)
#define CYCFG_PINS_H

#include "cycfg_notices.h"
#include "cy_gpio.h"
#include "cycfg_routing.h"
#if defined (CY_USING_HAL)
    #include "cyhal_hwmgr.h"
#endif //defined (CY_USING_HAL)
#if defined (CY_USING_HAL_LITE)
    #include "cyhal_hw_types.h"
#endif //defined (CY_USING_HAL_LITE)

#if defined(__cplusplus)
extern "C" {
#endif

#define RX_ENABLED 1U
#define RX_PORT GPIO_PRT0
#define RX_PORT_NUM 0U
#define RX_PIN 0U
#define RX_NUM 0U
#define RX_DRIVEMODE CY_GPIO_DM_HIGHZ
#define RX_INIT_DRIVESTATE 1
#ifndef ioss_0_port_0_pin_0_HSIOM
    #define ioss_0_port_0_pin_0_HSIOM HSIOM_SEL_GPIO
#endif
#define RX_HSIOM ioss_0_port_0_pin_0_HSIOM
#define RX_IRQ ioss_interrupts_gpio_0_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define RX_HAL_PORT_PIN P0_0
    #define RX P0_0
    #define RX_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define RX_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define RX_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define TX_ENABLED 1U
#define TX_PORT GPIO_PRT0
#define TX_PORT_NUM 0U
#define TX_PIN 1U
#define TX_NUM 1U
#define TX_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define TX_INIT_DRIVESTATE 1
#ifndef ioss_0_port_0_pin_1_HSIOM
    #define ioss_0_port_0_pin_1_HSIOM HSIOM_SEL_GPIO
#endif
#define TX_HSIOM ioss_0_port_0_pin_1_HSIOM
#define TX_IRQ ioss_interrupts_gpio_0_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define TX_HAL_PORT_PIN P0_1
    #define TX P0_1
    #define TX_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define TX_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define TX_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
    #define CYBSP_I2C_SCL (P0_2)
    #define CYBSP_S2G1_I2C_SCL CYBSP_I2C_SCL
    #define CYBSP_MIKROBUS_I2C_SCL CYBSP_I2C_SCL
    #define CYBSP_S2G2_I2C_SCL CYBSP_I2C_SCL
    #define CYBSP_I2C_SDA (P0_3)
    #define CYBSP_S2G1_I2C_SDA CYBSP_I2C_SDA
    #define CYBSP_MIKROBUS_I2C_SDA CYBSP_I2C_SDA
    #define CYBSP_S2G2_I2C_SDA CYBSP_I2C_SDA
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define LED_ENABLED 1U
#define LED_PORT GPIO_PRT10
#define LED_PORT_NUM 10U
#define LED_PIN 3U
#define LED_NUM 3U
#define LED_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define LED_INIT_DRIVESTATE 1
#ifndef ioss_0_port_10_pin_3_HSIOM
    #define ioss_0_port_10_pin_3_HSIOM HSIOM_SEL_GPIO
#endif
#define LED_HSIOM ioss_0_port_10_pin_3_HSIOM
#define LED_IRQ ioss_interrupts_gpio_10_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define LED_HAL_PORT_PIN P10_3
    #define LED P10_3
    #define LED_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define LED_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define LED_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_POT_ENABLED 1U
#define CYBSP_POT_PORT GPIO_PRT10
#define CYBSP_POT_PORT_NUM 10U
#define CYBSP_POT_PIN 4U
#define CYBSP_POT_NUM 4U
#define CYBSP_POT_DRIVEMODE CY_GPIO_DM_ANALOG
#define CYBSP_POT_INIT_DRIVESTATE 1
#ifndef ioss_0_port_10_pin_4_HSIOM
    #define ioss_0_port_10_pin_4_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_POT_HSIOM ioss_0_port_10_pin_4_HSIOM
#define CYBSP_POT_IRQ ioss_interrupts_gpio_10_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_POT_HAL_PORT_PIN P10_4
    #define CYBSP_POT P10_4
    #define CYBSP_POT_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_POT_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define CYBSP_POT_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_ANALOG
    #define CYBSP_A1 (P11_0)
    #define CYBSP_S2G1_GPIO1 CYBSP_A1
    #define CYBSP_S2G2_GPIO1 CYBSP_A1
    #define CYBSP_A2 (P11_1)
    #define CYBSP_MIKROBUS_INT CYBSP_A2
    #define CYBSP_A3 (P11_2)
    #define CYBSP_MIKROBUS_UART_RX (P12_0)
    #define CYBSP_MIKROBUS_UART_TX (P12_1)
    #define CYBSP_D9 (P12_2)
    #define CYBSP_D8 (P12_3)
    #define CYBSP_SPI_MISO (P13_0)
    #define CYBSP_S2G1_SPI_MISO CYBSP_SPI_MISO
    #define CYBSP_MIKROBUS_SPI_MISO CYBSP_SPI_MISO
    #define CYBSP_S2G2_SPI_MISO CYBSP_SPI_MISO
    #define CYBSP_SPI_MOSI (P13_1)
    #define CYBSP_S2G1_SPI_MOSI CYBSP_SPI_MOSI
    #define CYBSP_MIKROBUS_SPI_MOSI CYBSP_SPI_MOSI
    #define CYBSP_S2G2_SPI_MOSI CYBSP_SPI_MOSI
    #define CYBSP_SPI_CLK (P13_2)
    #define CYBSP_S2G1_SPI_SCK CYBSP_SPI_CLK
    #define CYBSP_MIKROBUS_SPI_SCK CYBSP_SPI_CLK
    #define CYBSP_S2G2_SPI_SCK CYBSP_SPI_CLK
    #define CYBSP_SPI_CS (P13_3)
    #define CYBSP_MIKROBUS_SPI_CS (P13_4)
    #define CYBSP_S2G2_SPI_CS (P13_5)
    #define CYBSP_S2G1_SPI_CS (P13_6)
    #define CYBSP_A4 (P13_7)
    #define CYBSP_S2G1_UART_RX (P14_0)
    #define CYBSP_S2G2_UART_RX CYBSP_S2G1_UART_RX
    #define CYBSP_S2G1_UART_TX (P14_1)
    #define CYBSP_S2G2_UART_TX CYBSP_S2G1_UART_TX
    #define CYBSP_ETH_REF_CLK (P18_0)
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define SDA_ENABLED 1U
#define SDA_PORT GPIO_PRT18
#define SDA_PORT_NUM 18U
#define SDA_PIN 1U
#define SDA_NUM 1U
#define SDA_DRIVEMODE CY_GPIO_DM_OD_DRIVESLOW
#define SDA_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_1_HSIOM
    #define ioss_0_port_18_pin_1_HSIOM HSIOM_SEL_GPIO
#endif
#define SDA_HSIOM ioss_0_port_18_pin_1_HSIOM
#define SDA_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define SDA_HAL_PORT_PIN P18_1
    #define SDA P18_1
    #define SDA_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define SDA_HAL_DIR CYHAL_GPIO_DIR_BIDIRECTIONAL 
    #define SDA_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_OPENDRAINDRIVESLOW
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define SCL_ENABLED 1U
#define SCL_PORT GPIO_PRT18
#define SCL_PORT_NUM 18U
#define SCL_PIN 2U
#define SCL_NUM 2U
#define SCL_DRIVEMODE CY_GPIO_DM_OD_DRIVESLOW
#define SCL_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_2_HSIOM
    #define ioss_0_port_18_pin_2_HSIOM HSIOM_SEL_GPIO
#endif
#define SCL_HSIOM ioss_0_port_18_pin_2_HSIOM
#define SCL_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define SCL_HAL_PORT_PIN P18_2
    #define SCL P18_2
    #define SCL_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define SCL_HAL_DIR CYHAL_GPIO_DIR_BIDIRECTIONAL 
    #define SCL_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_OPENDRAINDRIVESLOW
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define PWM3_ENABLED 1U
#define PWM3_PORT GPIO_PRT18
#define PWM3_PORT_NUM 18U
#define PWM3_PIN 4U
#define PWM3_NUM 4U
#define PWM3_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define PWM3_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_4_HSIOM
    #define ioss_0_port_18_pin_4_HSIOM HSIOM_SEL_GPIO
#endif
#define PWM3_HSIOM ioss_0_port_18_pin_4_HSIOM
#define PWM3_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define PWM3_HAL_PORT_PIN P18_4
    #define PWM3 P18_4
    #define PWM3_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define PWM3_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define PWM3_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define PWM4_ENABLED 1U
#define PWM4_PORT GPIO_PRT18
#define PWM4_PORT_NUM 18U
#define PWM4_PIN 5U
#define PWM4_NUM 5U
#define PWM4_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define PWM4_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_5_HSIOM
    #define ioss_0_port_18_pin_5_HSIOM HSIOM_SEL_GPIO
#endif
#define PWM4_HSIOM ioss_0_port_18_pin_5_HSIOM
#define PWM4_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define PWM4_HAL_PORT_PIN P18_5
    #define PWM4 P18_5
    #define PWM4_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define PWM4_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define PWM4_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define M2B_ENABLED 1U
#define M2B_PORT GPIO_PRT18
#define M2B_PORT_NUM 18U
#define M2B_PIN 6U
#define M2B_NUM 6U
#define M2B_DRIVEMODE CY_GPIO_DM_HIGHZ
#define M2B_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_6_HSIOM
    #define ioss_0_port_18_pin_6_HSIOM HSIOM_SEL_GPIO
#endif
#define M2B_HSIOM ioss_0_port_18_pin_6_HSIOM
#define M2B_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define M2B_HAL_PORT_PIN P18_6
    #define M2B P18_6
    #define M2B_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define M2B_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define M2B_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define M2A_ENABLED 1U
#define M2A_PORT GPIO_PRT18
#define M2A_PORT_NUM 18U
#define M2A_PIN 7U
#define M2A_NUM 7U
#define M2A_DRIVEMODE CY_GPIO_DM_HIGHZ
#define M2A_INIT_DRIVESTATE 1
#ifndef ioss_0_port_18_pin_7_HSIOM
    #define ioss_0_port_18_pin_7_HSIOM HSIOM_SEL_GPIO
#endif
#define M2A_HSIOM ioss_0_port_18_pin_7_HSIOM
#define M2A_IRQ ioss_interrupts_gpio_18_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define M2A_HAL_PORT_PIN P18_7
    #define M2A P18_7
    #define M2A_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define M2A_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define M2A_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define Con_TX_ENABLED 1U
#define Con_TX_PORT GPIO_PRT19
#define Con_TX_PORT_NUM 19U
#define Con_TX_PIN 0U
#define Con_TX_NUM 0U
#define Con_TX_DRIVEMODE CY_GPIO_DM_HIGHZ
#define Con_TX_INIT_DRIVESTATE 1
#ifndef ioss_0_port_19_pin_0_HSIOM
    #define ioss_0_port_19_pin_0_HSIOM HSIOM_SEL_GPIO
#endif
#define Con_TX_HSIOM ioss_0_port_19_pin_0_HSIOM
#define Con_TX_IRQ ioss_interrupts_gpio_19_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define Con_TX_HAL_PORT_PIN P19_0
    #define Con_TX P19_0
    #define Con_TX_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define Con_TX_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define Con_TX_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define Con_RX_ENABLED 1U
#define Con_RX_PORT GPIO_PRT19
#define Con_RX_PORT_NUM 19U
#define Con_RX_PIN 1U
#define Con_RX_NUM 1U
#define Con_RX_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define Con_RX_INIT_DRIVESTATE 1
#ifndef ioss_0_port_19_pin_1_HSIOM
    #define ioss_0_port_19_pin_1_HSIOM HSIOM_SEL_GPIO
#endif
#define Con_RX_HSIOM ioss_0_port_19_pin_1_HSIOM
#define Con_RX_IRQ ioss_interrupts_gpio_19_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define Con_RX_HAL_PORT_PIN P19_1
    #define Con_RX P19_1
    #define Con_RX_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define Con_RX_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define Con_RX_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
    #define CYBSP_MIKROBUS_PWM (P19_3)
    #define CYBSP_WCO_IN (P21_0)
    #define CYBSP_WCO_OUT (P21_1)
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_ECO_IN_ENABLED 1U
#define CYBSP_ECO_IN_PORT GPIO_PRT21
#define CYBSP_ECO_IN_PORT_NUM 21U
#define CYBSP_ECO_IN_PIN 2U
#define CYBSP_ECO_IN_NUM 2U
#define CYBSP_ECO_IN_DRIVEMODE CY_GPIO_DM_ANALOG
#define CYBSP_ECO_IN_INIT_DRIVESTATE 1
#ifndef ioss_0_port_21_pin_2_HSIOM
    #define ioss_0_port_21_pin_2_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_ECO_IN_HSIOM ioss_0_port_21_pin_2_HSIOM
#define CYBSP_ECO_IN_IRQ ioss_interrupts_gpio_21_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_ECO_IN_HAL_PORT_PIN P21_2
    #define CYBSP_ECO_IN P21_2
    #define CYBSP_ECO_IN_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_ECO_IN_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define CYBSP_ECO_IN_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_ANALOG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_ECO_OUT_ENABLED 1U
#define CYBSP_ECO_OUT_PORT GPIO_PRT21
#define CYBSP_ECO_OUT_PORT_NUM 21U
#define CYBSP_ECO_OUT_PIN 3U
#define CYBSP_ECO_OUT_NUM 3U
#define CYBSP_ECO_OUT_DRIVEMODE CY_GPIO_DM_ANALOG
#define CYBSP_ECO_OUT_INIT_DRIVESTATE 1
#ifndef ioss_0_port_21_pin_3_HSIOM
    #define ioss_0_port_21_pin_3_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_ECO_OUT_HSIOM ioss_0_port_21_pin_3_HSIOM
#define CYBSP_ECO_OUT_IRQ ioss_interrupts_gpio_21_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_ECO_OUT_HAL_PORT_PIN P21_3
    #define CYBSP_ECO_OUT P21_3
    #define CYBSP_ECO_OUT_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_ECO_OUT_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define CYBSP_ECO_OUT_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_ANALOG
    #define CYBSP_ETH_RX_CTL (P21_5)
    #define CYBSP_S2G1_PWM (P23_3)
    #define CYBSP_S2G2_PWM CYBSP_S2G1_PWM
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_SWO_ENABLED 1U
#define CYBSP_SWO_PORT GPIO_PRT23
#define CYBSP_SWO_PORT_NUM 23U
#define CYBSP_SWO_PIN 4U
#define CYBSP_SWO_NUM 4U
#define CYBSP_SWO_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define CYBSP_SWO_INIT_DRIVESTATE 1
#ifndef ioss_0_port_23_pin_4_HSIOM
    #define ioss_0_port_23_pin_4_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_SWO_HSIOM ioss_0_port_23_pin_4_HSIOM
#define CYBSP_SWO_IRQ ioss_interrupts_gpio_23_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_SWO_HAL_PORT_PIN P23_4
    #define CYBSP_SWO P23_4
    #define CYBSP_SWO_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_SWO_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define CYBSP_SWO_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_SWDCK_ENABLED 1U
#define CYBSP_SWDCK_PORT GPIO_PRT23
#define CYBSP_SWDCK_PORT_NUM 23U
#define CYBSP_SWDCK_PIN 5U
#define CYBSP_SWDCK_NUM 5U
#define CYBSP_SWDCK_DRIVEMODE CY_GPIO_DM_PULLDOWN
#define CYBSP_SWDCK_INIT_DRIVESTATE 1
#ifndef ioss_0_port_23_pin_5_HSIOM
    #define ioss_0_port_23_pin_5_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_SWDCK_HSIOM ioss_0_port_23_pin_5_HSIOM
#define CYBSP_SWDCK_IRQ ioss_interrupts_gpio_23_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_SWDCK_HAL_PORT_PIN P23_5
    #define CYBSP_SWDCK P23_5
    #define CYBSP_SWDCK_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_SWDCK_HAL_DIR CYHAL_GPIO_DIR_BIDIRECTIONAL 
    #define CYBSP_SWDCK_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_PULLDOWN
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_SWDIO_ENABLED 1U
#define CYBSP_SWDIO_PORT GPIO_PRT23
#define CYBSP_SWDIO_PORT_NUM 23U
#define CYBSP_SWDIO_PIN 6U
#define CYBSP_SWDIO_NUM 6U
#define CYBSP_SWDIO_DRIVEMODE CY_GPIO_DM_PULLUP
#define CYBSP_SWDIO_INIT_DRIVESTATE 1
#ifndef ioss_0_port_23_pin_6_HSIOM
    #define ioss_0_port_23_pin_6_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_SWDIO_HSIOM ioss_0_port_23_pin_6_HSIOM
#define CYBSP_SWDIO_IRQ ioss_interrupts_gpio_23_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_SWDIO_HAL_PORT_PIN P23_6
    #define CYBSP_SWDIO P23_6
    #define CYBSP_SWDIO_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_SWDIO_HAL_DIR CYHAL_GPIO_DIR_BIDIRECTIONAL 
    #define CYBSP_SWDIO_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_PULLUP
    #define CYBSP_DEBUG_UART_RX (P2_0)
    #define CYBSP_DEBUG_UART_TX (P2_1)
    #define CYBSP_ETH_RX_ERR (P2_2)
    #define CYBSP_ETH_MDIO (P3_0)
    #define CYBSP_ETH_MDC (P3_1)
    #define CYBSP_USER_LED2 (P5_1)
    #define LED2 CYBSP_USER_LED2
    #define CYBSP_CANFD_STB (P5_2)
    #define CYBSP_USER_BTN (P5_3)
    #define CYBSP_D4 (P6_1)
    #define CYBSP_QSPI_SCK (P6_3)
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define CYBSP_FLASH_RST_ENABLED 1U
#define CYBSP_FLASH_RST_PORT GPIO_PRT6
#define CYBSP_FLASH_RST_PORT_NUM 6U
#define CYBSP_FLASH_RST_PIN 4U
#define CYBSP_FLASH_RST_NUM 4U
#define CYBSP_FLASH_RST_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define CYBSP_FLASH_RST_INIT_DRIVESTATE 1
#ifndef ioss_0_port_6_pin_4_HSIOM
    #define ioss_0_port_6_pin_4_HSIOM HSIOM_SEL_GPIO
#endif
#define CYBSP_FLASH_RST_HSIOM ioss_0_port_6_pin_4_HSIOM
#define CYBSP_FLASH_RST_IRQ ioss_interrupts_gpio_6_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define CYBSP_FLASH_RST_HAL_PORT_PIN P6_4
    #define CYBSP_FLASH_RST P6_4
    #define CYBSP_FLASH_RST_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define CYBSP_FLASH_RST_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define CYBSP_FLASH_RST_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
    #define CYBSP_QSPI_SS (P7_0)
    #define CYBSP_QSPI_D0 (P7_1)
    #define CYBSP_QSPI_D1 (P7_2)
    #define CYBSP_QSPI_D2 (P7_3)
    #define CYBSP_QSPI_D3 (P7_4)
    #define CYBSP_MIKROBUS_RST (P7_5)
    #define CYBSP_S2G1_RST CYBSP_MIKROBUS_RST
    #define CYBSP_S2G2_RST CYBSP_MIKROBUS_RST
    #define CYBSP_CAN_TX (P8_0)
    #define CYBSP_CAN_RX (P8_1)
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define M1B_ENABLED 1U
#define M1B_PORT GPIO_PRT8
#define M1B_PORT_NUM 8U
#define M1B_PIN 2U
#define M1B_NUM 2U
#define M1B_DRIVEMODE CY_GPIO_DM_HIGHZ
#define M1B_INIT_DRIVESTATE 1
#ifndef ioss_0_port_8_pin_2_HSIOM
    #define ioss_0_port_8_pin_2_HSIOM HSIOM_SEL_GPIO
#endif
#define M1B_HSIOM ioss_0_port_8_pin_2_HSIOM
#define M1B_IRQ ioss_interrupts_gpio_8_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define M1B_HAL_PORT_PIN P8_2
    #define M1B P8_2
    #define M1B_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define M1B_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define M1B_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define M1A_ENABLED 1U
#define M1A_PORT GPIO_PRT8
#define M1A_PORT_NUM 8U
#define M1A_PIN 3U
#define M1A_NUM 3U
#define M1A_DRIVEMODE CY_GPIO_DM_HIGHZ
#define M1A_INIT_DRIVESTATE 1
#ifndef ioss_0_port_8_pin_3_HSIOM
    #define ioss_0_port_8_pin_3_HSIOM HSIOM_SEL_GPIO
#endif
#define M1A_HSIOM ioss_0_port_8_pin_3_HSIOM
#define M1A_IRQ ioss_interrupts_gpio_8_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define M1A_HAL_PORT_PIN P8_3
    #define M1A P8_3
    #define M1A_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define M1A_HAL_DIR CYHAL_GPIO_DIR_INPUT 
    #define M1A_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_NONE
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define PWM1_ENABLED 1U
#define PWM1_PORT GPIO_PRT9
#define PWM1_PORT_NUM 9U
#define PWM1_PIN 0U
#define PWM1_NUM 0U
#define PWM1_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define PWM1_INIT_DRIVESTATE 1
#ifndef ioss_0_port_9_pin_0_HSIOM
    #define ioss_0_port_9_pin_0_HSIOM HSIOM_SEL_GPIO
#endif
#define PWM1_HSIOM ioss_0_port_9_pin_0_HSIOM
#define PWM1_IRQ ioss_interrupts_gpio_9_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define PWM1_HAL_PORT_PIN P9_0
    #define PWM1 P9_0
    #define PWM1_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define PWM1_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define PWM1_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
#define PWM2_ENABLED 1U
#define PWM2_PORT GPIO_PRT9
#define PWM2_PORT_NUM 9U
#define PWM2_PIN 1U
#define PWM2_NUM 1U
#define PWM2_DRIVEMODE CY_GPIO_DM_STRONG_IN_OFF
#define PWM2_INIT_DRIVESTATE 1
#ifndef ioss_0_port_9_pin_1_HSIOM
    #define ioss_0_port_9_pin_1_HSIOM HSIOM_SEL_GPIO
#endif
#define PWM2_HSIOM ioss_0_port_9_pin_1_HSIOM
#define PWM2_IRQ ioss_interrupts_gpio_9_IRQn
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    #define PWM2_HAL_PORT_PIN P9_1
    #define PWM2 P9_1
    #define PWM2_HAL_IRQ CYHAL_GPIO_IRQ_NONE
    #define PWM2_HAL_DIR CYHAL_GPIO_DIR_OUTPUT 
    #define PWM2_HAL_DRIVEMODE CYHAL_GPIO_DRIVE_STRONG
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)

extern const cy_stc_gpio_pin_config_t RX_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t RX_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t TX_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t TX_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t LED_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t LED_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_POT_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_POT_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t SDA_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t SDA_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t SCL_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t SCL_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t PWM3_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t PWM3_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t PWM4_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t PWM4_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t M2B_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t M2B_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t M2A_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t M2A_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t Con_TX_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t Con_TX_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t Con_RX_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t Con_RX_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_ECO_IN_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_ECO_IN_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_ECO_OUT_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_ECO_OUT_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_SWO_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_SWO_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_SWDCK_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_SWDCK_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_SWDIO_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_SWDIO_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t CYBSP_FLASH_RST_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t CYBSP_FLASH_RST_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t M1B_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t M1B_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t M1A_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t M1A_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t PWM1_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t PWM1_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
extern const cy_stc_gpio_pin_config_t PWM2_config;
#if defined (CY_USING_HAL) || (CY_USING_HAL_LITE)
    extern const cyhal_resource_inst_t PWM2_obj;
#endif //defined (CY_USING_HAL) || (CY_USING_HAL_LITE)

void init_cycfg_pins(void);
void reserve_cycfg_pins(void);

#if defined(__cplusplus)
}
#endif


#endif /* CYCFG_PINS_H */
