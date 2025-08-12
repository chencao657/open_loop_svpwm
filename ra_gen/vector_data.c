/* generated vector source file - do not edit */
        #include "bsp_api.h"
        /* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
        #if VECTOR_DATA_IRQ_COUNT > 0
        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_MAX_ENTRIES] BSP_PLACE_IN_SECTION(BSP_SECTION_APPLICATION_VECTORS) =
        {
                        [0] = sci_b_uart_rxi_isr, /* SCI0 RXI (Receive data full) */
            [1] = sci_b_uart_txi_isr, /* SCI0 TXI (Transmit data empty) */
            [2] = sci_b_uart_tei_isr, /* SCI0 TEI (Transmit end) */
            [3] = sci_b_uart_eri_isr, /* SCI0 ERI (Receive error) */
            [4] = sci_b_uart_rxi_isr, /* SCI1 RXI (Receive data full) */
            [5] = sci_b_uart_txi_isr, /* SCI1 TXI (Transmit data empty) */
            [6] = sci_b_uart_tei_isr, /* SCI1 TEI (Transmit end) */
            [7] = sci_b_uart_eri_isr, /* SCI1 ERI (Receive error) */
            [8] = gpt_counter_overflow_isr, /* GPT0 COUNTER OVERFLOW (Overflow) */
            [9] = gpt_counter_underflow_isr, /* GPT0 COUNTER UNDERFLOW (Underflow) */
            [10] = adc_b_calend0_isr, /* ADC CALEND0 (End of calibration of A/D converter unit 0) */
            [11] = adc_b_calend1_isr, /* ADC CALEND1 (End of calibration of A/D converter unit 1) */
            [12] = adc_b_adi0_isr, /* ADC ADI0 (End of A/D scanning operation(Gr.0)) */
            [13] = adc_b_adi1_isr, /* ADC ADI1 (End of A/D scanning operation(Gr.1)) */
            [14] = gpt_capture_compare_b_isr, /* GPT4 CAPTURE COMPARE B (Capture/Compare match B) */
            [15] = gpt_capture_compare_a_isr, /* GPT5 CAPTURE COMPARE A (Capture/Compare match A) */
            [16] = gpt_capture_compare_b_isr, /* GPT5 CAPTURE COMPARE B (Capture/Compare match B) */
        };
        #if BSP_FEATURE_ICU_HAS_IELSR
        const bsp_interrupt_event_t g_interrupt_event_link_select[BSP_ICU_VECTOR_MAX_ENTRIES] =
        {
            [0] = BSP_PRV_VECT_ENUM(EVENT_SCI0_RXI,GROUP0), /* SCI0 RXI (Receive data full) */
            [1] = BSP_PRV_VECT_ENUM(EVENT_SCI0_TXI,GROUP1), /* SCI0 TXI (Transmit data empty) */
            [2] = BSP_PRV_VECT_ENUM(EVENT_SCI0_TEI,GROUP2), /* SCI0 TEI (Transmit end) */
            [3] = BSP_PRV_VECT_ENUM(EVENT_SCI0_ERI,GROUP3), /* SCI0 ERI (Receive error) */
            [4] = BSP_PRV_VECT_ENUM(EVENT_SCI1_RXI,GROUP4), /* SCI1 RXI (Receive data full) */
            [5] = BSP_PRV_VECT_ENUM(EVENT_SCI1_TXI,GROUP5), /* SCI1 TXI (Transmit data empty) */
            [6] = BSP_PRV_VECT_ENUM(EVENT_SCI1_TEI,GROUP6), /* SCI1 TEI (Transmit end) */
            [7] = BSP_PRV_VECT_ENUM(EVENT_SCI1_ERI,GROUP7), /* SCI1 ERI (Receive error) */
            [8] = BSP_PRV_VECT_ENUM(EVENT_GPT0_COUNTER_OVERFLOW,GROUP0), /* GPT0 COUNTER OVERFLOW (Overflow) */
            [9] = BSP_PRV_VECT_ENUM(EVENT_GPT0_COUNTER_UNDERFLOW,GROUP1), /* GPT0 COUNTER UNDERFLOW (Underflow) */
            [10] = BSP_PRV_VECT_ENUM(EVENT_ADC12_CALEND0,GROUP2), /* ADC CALEND0 (End of calibration of A/D converter unit 0) */
            [11] = BSP_PRV_VECT_ENUM(EVENT_ADC12_CALEND1,GROUP3), /* ADC CALEND1 (End of calibration of A/D converter unit 1) */
            [12] = BSP_PRV_VECT_ENUM(EVENT_ADC12_ADI0,GROUP4), /* ADC ADI0 (End of A/D scanning operation(Gr.0)) */
            [13] = BSP_PRV_VECT_ENUM(EVENT_ADC12_ADI1,GROUP5), /* ADC ADI1 (End of A/D scanning operation(Gr.1)) */
            [14] = BSP_PRV_VECT_ENUM(EVENT_GPT4_CAPTURE_COMPARE_B,GROUP6), /* GPT4 CAPTURE COMPARE B (Capture/Compare match B) */
            [15] = BSP_PRV_VECT_ENUM(EVENT_GPT5_CAPTURE_COMPARE_A,GROUP7), /* GPT5 CAPTURE COMPARE A (Capture/Compare match A) */
            [16] = BSP_PRV_VECT_ENUM(EVENT_GPT5_CAPTURE_COMPARE_B,GROUP0), /* GPT5 CAPTURE COMPARE B (Capture/Compare match B) */
        };
        #endif
        #endif