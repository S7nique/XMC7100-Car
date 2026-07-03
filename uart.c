#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "cy_scb_uart.h"

#include "uart.h"
/*******************************************************************************
*            Global variables
*******************************************************************************/
/* Initialize flags */
uint8_t rx_dma_error = 0;   /* RxDma error flag */
uint8_t tx_dma_error = 0;   /* TxDma error flag */
uint8_t rx_dma_done = 0;    /* RxDma done flag */
uint8_t uart_error = 0;
uint32_t active_descr = DMA_DESCR0; /* flag to control which descriptor to use */
CY_SECTION_SHAREDMEM uint8_t rx_dma_uart_buffer_a[BUFFER_SIZE];
CY_SECTION_SHAREDMEM uint8_t rx_dma_uart_buffer_b[BUFFER_SIZE];


/*******************************************************************************
*            Forward declaration
*******************************************************************************/

void handle_error(void);

void UartDma_Ini()
{
	cy_en_scb_uart_status_t init_status;
	cy_stc_scb_uart_context_t KIT_UART_context;

	cy_stc_sysint_t KIT_UART_INT_cfg =
	{
	    .intrSrc = ( (NvicMux3_IRQn << 16) | KIT_UART_IRQ ),
	    .intrPriority = 7u,
	};

	cy_stc_sysint_t RX_DMA_INT_cfg =
	{
	    .intrSrc      = ( (NvicMux3_IRQn << 16) | (IRQn_Type) RxDma_IRQ ),
	    .intrPriority = 6u,
	};

	cy_stc_sysint_t TX_DMA_INT_cfg =
	{
	    .intrSrc      = ( (NvicMux2_IRQn << 16) | (IRQn_Type) TxDma_IRQ ),
	    .intrPriority = 6u,
	};
	/* Configure DMA Rx and Tx channels for operation */
    configure_rx_dma(rx_dma_uart_buffer_a, rx_dma_uart_buffer_b, &RX_DMA_INT_cfg);
	configure_tx_dma(rx_dma_uart_buffer_a, &TX_DMA_INT_cfg);

	/* Initialize and enable interrupt from UART. The UART interrupt sources
	    *  are enabled in the Component GUI */
	Cy_SysInt_Init(&KIT_UART_INT_cfg, &Isr_UART);
	NVIC_EnableIRQ((IRQn_Type) NvicMux3_IRQn);

	/* Start UART operation */
	init_status = Cy_SCB_UART_Init(KIT_UART_HW, &KIT_UART_config, &KIT_UART_context);
	if (init_status!=CY_SCB_UART_SUCCESS)
	{
	    handle_error();
	}
	Cy_SCB_UART_Enable(KIT_UART_HW);

}






/*******************************************************************************
* Function Name: configure_rx_dma
********************************************************************************
*
* Summary:
* Configures DMA Rx channel for operation.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void configure_rx_dma(uint8_t* buffer_a, uint8_t* buffer_b, cy_stc_sysint_t* int_config)
{
    cy_en_dma_status_t dma_init_status;

    /* Initialize descriptor 1 */
    dma_init_status = Cy_DMA_Descriptor_Init(&RxDma_Descriptor_0, &RxDma_Descriptor_0_config);
    if (dma_init_status!=CY_DMA_SUCCESS)
    {
        handle_error();
    }

    /* Initialize descriptor 2 */
    dma_init_status = Cy_DMA_Descriptor_Init(&RxDma_Descriptor_1, &RxDma_Descriptor_1_config);
    if (dma_init_status!=CY_DMA_SUCCESS)
    {
        handle_error();
    }

    dma_init_status = Cy_DMA_Channel_Init(RxDma_HW, RxDma_CHANNEL, &RxDma_channelConfig);
    if (dma_init_status!=CY_DMA_SUCCESS)
    {
        handle_error();
    }

    /* Set source and destination address for descriptor 1 */
    Cy_DMA_Descriptor_SetSrcAddress(&RxDma_Descriptor_0, (uint32_t *) &KIT_UART_HW->RX_FIFO_RD);
    Cy_DMA_Descriptor_SetDstAddress(&RxDma_Descriptor_0, (uint32_t *) buffer_a);

    /* Set source and destination address for descriptor 2 */
    Cy_DMA_Descriptor_SetSrcAddress(&RxDma_Descriptor_1, (uint32_t *) &KIT_UART_HW->RX_FIFO_RD);
    Cy_DMA_Descriptor_SetDstAddress(&RxDma_Descriptor_1, (uint32_t *) buffer_b);

    SCB_CleanDCache_by_Addr((uint32_t*)&KIT_UART_HW->RX_FIFO_RD, (int32_t)sizeof(KIT_UART_HW->RX_FIFO_RD));
    SCB_CleanDCache_by_Addr((uint32_t*)&RxDma_Descriptor_0, (int32_t)sizeof(RxDma_Descriptor_0));
    SCB_CleanDCache_by_Addr((uint32_t*)&RxDma_Descriptor_1, (int32_t)sizeof(RxDma_Descriptor_1));

    Cy_DMA_Channel_SetDescriptor(RxDma_HW, RxDma_CHANNEL, &RxDma_Descriptor_0);

    /* Initialize and enable interrupt from RxDma */
    Cy_SysInt_Init  (int_config, &rx_dma_complete);
    NVIC_EnableIRQ((IRQn_Type) NvicMux3_IRQn);

    /* Enable DMA interrupt source. */
    Cy_DMA_Channel_SetInterruptMask(RxDma_HW, RxDma_CHANNEL, CY_DMA_INTR_MASK);

    /* Enable channel and DMA block to start descriptor execution process */
    Cy_DMA_Channel_Enable(RxDma_HW, RxDma_CHANNEL);
    Cy_DMA_Enable(RxDma_HW);
}

/*******************************************************************************
* Function Name: configure_tx_dma
********************************************************************************
*
* Summary:
* Configures DMA Tx channel for operation.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void configure_tx_dma(uint8_t* buffer_a, cy_stc_sysint_t* int_config)
{
    cy_en_dma_status_t dma_init_status;

    /* Init descriptor */
    dma_init_status = Cy_DMA_Descriptor_Init(&TxDma_Descriptor_0, &TxDma_Descriptor_0_config);
    if (dma_init_status!=CY_DMA_SUCCESS)
    {
        handle_error();
    }
    dma_init_status = Cy_DMA_Channel_Init(TxDma_HW, TxDma_CHANNEL, &TxDma_channelConfig);
    if (dma_init_status!=CY_DMA_SUCCESS)
    {
        handle_error();
    }

    /* Set source and destination for descriptor 1 */
    Cy_DMA_Descriptor_SetSrcAddress(&TxDma_Descriptor_0, (uint32_t *) buffer_a);
    Cy_DMA_Descriptor_SetDstAddress(&TxDma_Descriptor_0, (uint32_t *) &KIT_UART_HW->TX_FIFO_WR);

    SCB_CleanDCache_by_Addr((uint32_t*)&KIT_UART_HW->TX_FIFO_WR, (int32_t)sizeof(KIT_UART_HW->TX_FIFO_WR));
    SCB_CleanDCache_by_Addr((uint32_t*)&TxDma_Descriptor_0, (int32_t)sizeof(TxDma_Descriptor_0));

    /* Set next descriptor to NULL to stop the chain execution after descriptor 1
    *  is completed.
    */
    Cy_DMA_Descriptor_SetNextDescriptor(Cy_DMA_Channel_GetCurrentDescriptor(TxDma_HW, TxDma_CHANNEL), NULL);

    /* Initialize and enable the interrupt from TxDma */
    Cy_SysInt_Init  (int_config, &tx_dma_complete);
    NVIC_EnableIRQ((IRQn_Type) NvicMux2_IRQn);

    /* Enable DMA interrupt source */
    Cy_DMA_Channel_SetInterruptMask(TxDma_HW, TxDma_CHANNEL, CY_DMA_INTR_MASK);

    /* Enable Data Write block but keep channel disabled to not trigger
    *  descriptor execution because TX FIFO is empty and SCB keeps active level
    *  for DMA.
    */
    Cy_DMA_Enable(TxDma_HW);
}


/*******************************************************************************
* Function Name: rx_dma_complete
********************************************************************************
*
* Summary:
*  Handles Rx Dma descriptor completion interrupt source: triggers Tx Dma to
*  transfer back data received by the Rx Dma descriptor.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void rx_dma_complete(void)
{
	//volatile cy_en_dma_intr_cause_t state_test;
    Cy_DMA_Channel_ClearInterrupt(RxDma_HW, RxDma_CHANNEL);

    //state_test= Cy_DMA_Channel_GetStatus(RxDma_HW, RxDma_CHANNEL);
    /* Check interrupt cause to capture errors. */
    if (CY_DMA_INTR_CAUSE_COMPLETION == Cy_DMA_Channel_GetStatus(RxDma_HW, RxDma_CHANNEL))
  //  if(state_test & CY_DMA_INTR_CAUSE_COMPLETION)
    {
        rx_dma_done = 1;
    }
    else
    {
        /* DMA error occurred while RX operations */
        rx_dma_error = 1;
    }

}


/*******************************************************************************
* Function Name: tx_dma_complete
********************************************************************************
*
* Summary:
*  Handles Tx Dma descriptor completion interrupt source: only used for
*  indication.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void tx_dma_complete(void)
{
    /* Check interrupt cause to capture errors.
    *  Note that next descriptor is NULL to stop descriptor execution */
    if ((CY_DMA_INTR_CAUSE_COMPLETION    != Cy_DMA_Channel_GetStatus(TxDma_HW, TxDma_CHANNEL)) &&
        (CY_DMA_INTR_CAUSE_CURR_PTR_NULL != Cy_DMA_Channel_GetStatus(TxDma_HW, TxDma_CHANNEL)))
    {
        /* DMA error occurred while TX operations */
        tx_dma_error = 1;
    }
    Cy_DMA_Channel_ClearInterrupt(TxDma_HW, TxDma_CHANNEL);
}

void Isr_UART(void)
{
    uint32_t intrSrcRx;
    uint32_t intrSrcTx;

    /* Get RX interrupt sources */
    intrSrcRx = Cy_SCB_UART_GetRxFifoStatus(KIT_UART_HW);
    Cy_SCB_UART_ClearRxFifoStatus(KIT_UART_HW, intrSrcRx);

    /* Get TX interrupt sources */
    intrSrcTx = Cy_SCB_UART_GetTxFifoStatus(KIT_UART_HW);
    Cy_SCB_UART_ClearTxFifoStatus(KIT_UART_HW, intrSrcTx);

    /* RX overflow or RX underflow or RX overflow occured */
    uart_error = 1;
}

void Uart_Handle()
{
	/* Indicate status if RxDma error or TxDma error or UART error occurs */
	if ((rx_dma_error==1) | (tx_dma_error==1) | (uart_error==1))
	{
	    handle_error();
	}

	/* Handle RxDma complete */
	if (rx_dma_done==1)
	{
	    /* Ping Pong between rx_dma_uart_buffer_a and rx_dma_uart_buffer_b */
	    /* Ping Pong buffers give firmware time to pull the data out of one or the other buffer */
	    if (DMA_DESCR0 == active_descr)
	    {
	    	/* Set source RX Buffer A as source for TxDMA */
	    	Cy_DMA_Descriptor_SetSrcAddress(&TxDma_Descriptor_0, (uint32_t *) rx_dma_uart_buffer_a);
	    	Cy_DMA_Channel_SetDescriptor(RxDma_HW, RxDma_CHANNEL, &RxDma_Descriptor_1);
	    	active_descr = DMA_DESCR1;
	    }
	    else
	    {
	    	/* Set source RX Buffer B as source for TxDMA */
	    	Cy_DMA_Descriptor_SetSrcAddress(&TxDma_Descriptor_0, (uint32_t *) rx_dma_uart_buffer_b);
	    	Cy_DMA_Channel_SetDescriptor(RxDma_HW, RxDma_CHANNEL, &RxDma_Descriptor_0);
	    	active_descr = DMA_DESCR0;
	    }

	    	SCB_CleanDCache_by_Addr((uint32_t*)&TxDma_Descriptor_0, (int32_t)sizeof(TxDma_Descriptor_0));

	    	Cy_DMA_Channel_SetDescriptor(TxDma_HW, TxDma_CHANNEL, &TxDma_Descriptor_0);
	    	Cy_DMA_Channel_Enable(TxDma_HW, TxDma_CHANNEL);
	    	rx_dma_done = 0;
	}
}

void handle_error(void)
{
     /* Disable all interrupts. */
    __disable_irq();

    CY_ASSERT(0);
}
