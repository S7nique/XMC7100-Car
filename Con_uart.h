#ifndef CON_UART_H_
#define CON_UART_H_

#include <stdint.h>
#include "cycfg.h"

#define DMA_DESCR_con_0       (0u)
#define DMA_DESCR_con_1       (1u)
#define BUFFER_SIZE_con       (1u)

void UartDma_Ini_con(void);
void configure_tx_dma_con(uint8_t *buffer, cy_stc_sysint_t *int_config);
void configure_rx_dma_con(uint8_t *buffer_a, uint8_t *buffer_b, cy_stc_sysint_t *int_config);
void rx_dma_complete_con(void);
void tx_dma_complete_con(void);
void Isr_UART_con(void);
void Uart_Handle_con(void);
uint8_t Uart_Get_Error_Count_con(void);

#endif /* CON_UART_H_ */
