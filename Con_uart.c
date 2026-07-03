#include "Con_uart.h"

#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_peripherals.h"
#include "protocol.h"

uint8_t rx_dma_error_con = 0;
uint8_t tx_dma_error_con = 0;
uint8_t rx_dma_done_con = 0;
uint8_t uart_error_con = 0;
uint32_t active_descr_con = DMA_DESCR_con_0;

CY_SECTION_SHAREDMEM uint8_t rx_dma_uart_buffer_con_a[BUFFER_SIZE_con];
CY_SECTION_SHAREDMEM uint8_t rx_dma_uart_buffer_con_b[BUFFER_SIZE_con];

static cy_stc_scb_uart_context_t s_con_uart_context;

static void handle_error_con(void)
{
    __disable_irq();
    CY_ASSERT(0);
}

void UartDma_Ini_con(void)
{
    cy_stc_sysint_t uart_int_cfg =
    {
        .intrSrc = ((NvicMux5_IRQn << 16) | Con_UART_IRQ),
        .intrPriority = 6u,
    };

    cy_stc_sysint_t rx_dma_int_cfg =
    {
        .intrSrc = ((NvicMux5_IRQn << 16) | (IRQn_Type)ConRxDma_IRQ),
        .intrPriority = 5u,
    };

    cy_stc_sysint_t tx_dma_int_cfg =
    {
        .intrSrc = ((NvicMux4_IRQn << 16) | (IRQn_Type)ConTxDma_IRQ),
        .intrPriority = 5u,
    };

    configure_rx_dma_con(rx_dma_uart_buffer_con_a, rx_dma_uart_buffer_con_b, &rx_dma_int_cfg);
    configure_tx_dma_con(rx_dma_uart_buffer_con_a, &tx_dma_int_cfg);

    Cy_SysInt_Init(&uart_int_cfg, &Isr_UART_con);
    NVIC_EnableIRQ((IRQn_Type)NvicMux5_IRQn);

    if (Cy_SCB_UART_Init(Con_UART_HW, &Con_UART_config, &s_con_uart_context) != CY_SCB_UART_SUCCESS)
    {
        handle_error_con();
    }

    Cy_SCB_UART_Enable(Con_UART_HW);
}

void configure_rx_dma_con(uint8_t *buffer_a, uint8_t *buffer_b, cy_stc_sysint_t *int_config)
{
    if (Cy_DMA_Descriptor_Init(&ConRxDma_Descriptor_0, &ConRxDma_Descriptor_0_config) != CY_DMA_SUCCESS)
    {
        handle_error_con();
    }

    if (Cy_DMA_Descriptor_Init(&ConRxDma_Descriptor_1, &ConRxDma_Descriptor_1_config) != CY_DMA_SUCCESS)
    {
        handle_error_con();
    }

    if (Cy_DMA_Channel_Init(ConRxDma_HW, ConRxDma_CHANNEL, &ConRxDma_channelConfig) != CY_DMA_SUCCESS)
    {
        handle_error_con();
    }

    Cy_DMA_Descriptor_SetSrcAddress(&ConRxDma_Descriptor_0, (uint32_t *)&Con_UART_HW->RX_FIFO_RD);
    Cy_DMA_Descriptor_SetDstAddress(&ConRxDma_Descriptor_0, (uint32_t *)buffer_a);
    Cy_DMA_Descriptor_SetSrcAddress(&ConRxDma_Descriptor_1, (uint32_t *)&Con_UART_HW->RX_FIFO_RD);
    Cy_DMA_Descriptor_SetDstAddress(&ConRxDma_Descriptor_1, (uint32_t *)buffer_b);

    SCB_CleanDCache_by_Addr((uint32_t *)&ConRxDma_Descriptor_0, (int32_t)sizeof(ConRxDma_Descriptor_0));
    SCB_CleanDCache_by_Addr((uint32_t *)&ConRxDma_Descriptor_1, (int32_t)sizeof(ConRxDma_Descriptor_1));

    Cy_DMA_Channel_SetDescriptor(ConRxDma_HW, ConRxDma_CHANNEL, &ConRxDma_Descriptor_0);

    Cy_SysInt_Init(int_config, &rx_dma_complete_con);
    NVIC_EnableIRQ((IRQn_Type)NvicMux5_IRQn);

    Cy_DMA_Channel_SetInterruptMask(ConRxDma_HW, ConRxDma_CHANNEL, CY_DMA_INTR_MASK);
    Cy_DMA_Channel_Enable(ConRxDma_HW, ConRxDma_CHANNEL);
    Cy_DMA_Enable(ConRxDma_HW);
}

void configure_tx_dma_con(uint8_t *buffer, cy_stc_sysint_t *int_config)
{
    if (Cy_DMA_Descriptor_Init(&ConTxDma_Descriptor_0, &ConTxDma_Descriptor_0_config) != CY_DMA_SUCCESS)
    {
        handle_error_con();
    }

    if (Cy_DMA_Channel_Init(ConTxDma_HW, ConTxDma_CHANNEL, &ConTxDma_channelConfig) != CY_DMA_SUCCESS)
    {
        handle_error_con();
    }

    Cy_DMA_Descriptor_SetSrcAddress(&ConTxDma_Descriptor_0, (uint32_t *)buffer);
    Cy_DMA_Descriptor_SetDstAddress(&ConTxDma_Descriptor_0, (uint32_t *)&Con_UART_HW->TX_FIFO_WR);
    Cy_DMA_Descriptor_SetNextDescriptor(&ConTxDma_Descriptor_0, NULL);

    SCB_CleanDCache_by_Addr((uint32_t *)&ConTxDma_Descriptor_0, (int32_t)sizeof(ConTxDma_Descriptor_0));

    Cy_SysInt_Init(int_config, &tx_dma_complete_con);
    NVIC_EnableIRQ((IRQn_Type)NvicMux4_IRQn);

    Cy_DMA_Channel_SetInterruptMask(ConTxDma_HW, ConTxDma_CHANNEL, CY_DMA_INTR_MASK);
    Cy_DMA_Enable(ConTxDma_HW);
}

void rx_dma_complete_con(void)
{
    Cy_DMA_Channel_ClearInterrupt(ConRxDma_HW, ConRxDma_CHANNEL);

    if (CY_DMA_INTR_CAUSE_COMPLETION == Cy_DMA_Channel_GetStatus(ConRxDma_HW, ConRxDma_CHANNEL))
    {
        rx_dma_done_con = 1;
    }
    else
    {
        rx_dma_error_con = 1;
    }
}

void tx_dma_complete_con(void)
{
    cy_en_dma_intr_cause_t status = Cy_DMA_Channel_GetStatus(ConTxDma_HW, ConTxDma_CHANNEL);

    if ((status != CY_DMA_INTR_CAUSE_COMPLETION) &&
        (status != CY_DMA_INTR_CAUSE_CURR_PTR_NULL))
    {
        tx_dma_error_con = 1;
    }

    Cy_DMA_Channel_ClearInterrupt(ConTxDma_HW, ConTxDma_CHANNEL);
}

void Isr_UART_con(void)
{
    uint32_t intr_src_rx = Cy_SCB_UART_GetRxFifoStatus(Con_UART_HW);
    uint32_t intr_src_tx = Cy_SCB_UART_GetTxFifoStatus(Con_UART_HW);

    Cy_SCB_UART_ClearRxFifoStatus(Con_UART_HW, intr_src_rx);
    Cy_SCB_UART_ClearTxFifoStatus(Con_UART_HW, intr_src_tx);

    uart_error_con = 1;
}

void Uart_Handle_con(void)
{
    if ((rx_dma_error_con == 1u) || (tx_dma_error_con == 1u) || (uart_error_con == 1u))
    {
        handle_error_con();
    }

    if (rx_dma_done_con == 0u)
    {
        return;
    }

    if (active_descr_con == DMA_DESCR_con_0)
    {
        SCB_InvalidateDCache_by_Addr((uint32_t *)rx_dma_uart_buffer_con_a, BUFFER_SIZE_con);
        Upper_Data_Receive(rx_dma_uart_buffer_con_a[0]);
        Cy_DMA_Channel_SetDescriptor(ConRxDma_HW, ConRxDma_CHANNEL, &ConRxDma_Descriptor_1);
        active_descr_con = DMA_DESCR_con_1;
    }
    else
    {
        SCB_InvalidateDCache_by_Addr((uint32_t *)rx_dma_uart_buffer_con_b, BUFFER_SIZE_con);
        Upper_Data_Receive(rx_dma_uart_buffer_con_b[0]);
        Cy_DMA_Channel_SetDescriptor(ConRxDma_HW, ConRxDma_CHANNEL, &ConRxDma_Descriptor_0);
        active_descr_con = DMA_DESCR_con_0;
    }

    Cy_DMA_Channel_Enable(ConRxDma_HW, ConRxDma_CHANNEL);
    rx_dma_done_con = 0;
}
