/*
 * uart.h
 *
 *  Created on: 2025年4月3日
 *      Author: admin
 */

#ifndef UART_H_
#define UART_H_
#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "cy_scb_uart.h"
/*******************************************************************************
*            Constants
*******************************************************************************/
#define DMA_DESCR0       (0u)
#define DMA_DESCR1       (1u)
#define BUFFER_SIZE      (1u)

/*******************************************************************************
*        Function Prototypes
*******************************************************************************/
void UartDma_Ini(void);
void configure_tx_dma(uint8_t*, cy_stc_sysint_t* );
void configure_rx_dma(uint8_t*, uint8_t*, cy_stc_sysint_t*);
void rx_dma_complete(void);
void tx_dma_complete(void);
void Isr_UART(void);
void Uart_Handle(void);

#endif /* UART_H_ */
