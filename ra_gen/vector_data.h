/* generated vector header file - do not edit */
        #ifndef VECTOR_DATA_H
        #define VECTOR_DATA_H
        #ifdef __cplusplus
        extern "C" {
        #endif
                /* Number of interrupts allocated */
        #ifndef VECTOR_DATA_IRQ_COUNT
        #define VECTOR_DATA_IRQ_COUNT    (17)
        #endif
        /* ISR prototypes */
        void sci_b_uart_rxi_isr(void);
        void sci_b_uart_txi_isr(void);
        void sci_b_uart_tei_isr(void);
        void sci_b_uart_eri_isr(void);
        void gpt_counter_overflow_isr(void);
        void gpt_counter_underflow_isr(void);
        void adc_b_calend0_isr(void);
        void adc_b_calend1_isr(void);
        void adc_b_adi0_isr(void);
        void adc_b_adi1_isr(void);
        void gpt_capture_compare_b_isr(void);
        void gpt_capture_compare_a_isr(void);

        /* Vector table allocations */
        #define VECTOR_NUMBER_SCI0_RXI ((IRQn_Type) 0) /* SCI0 RXI (Receive data full) */
        #define SCI0_RXI_IRQn          ((IRQn_Type) 0) /* SCI0 RXI (Receive data full) */
        #define VECTOR_NUMBER_SCI0_TXI ((IRQn_Type) 1) /* SCI0 TXI (Transmit data empty) */
        #define SCI0_TXI_IRQn          ((IRQn_Type) 1) /* SCI0 TXI (Transmit data empty) */
        #define VECTOR_NUMBER_SCI0_TEI ((IRQn_Type) 2) /* SCI0 TEI (Transmit end) */
        #define SCI0_TEI_IRQn          ((IRQn_Type) 2) /* SCI0 TEI (Transmit end) */
        #define VECTOR_NUMBER_SCI0_ERI ((IRQn_Type) 3) /* SCI0 ERI (Receive error) */
        #define SCI0_ERI_IRQn          ((IRQn_Type) 3) /* SCI0 ERI (Receive error) */
        #define VECTOR_NUMBER_SCI1_RXI ((IRQn_Type) 4) /* SCI1 RXI (Receive data full) */
        #define SCI1_RXI_IRQn          ((IRQn_Type) 4) /* SCI1 RXI (Receive data full) */
        #define VECTOR_NUMBER_SCI1_TXI ((IRQn_Type) 5) /* SCI1 TXI (Transmit data empty) */
        #define SCI1_TXI_IRQn          ((IRQn_Type) 5) /* SCI1 TXI (Transmit data empty) */
        #define VECTOR_NUMBER_SCI1_TEI ((IRQn_Type) 6) /* SCI1 TEI (Transmit end) */
        #define SCI1_TEI_IRQn          ((IRQn_Type) 6) /* SCI1 TEI (Transmit end) */
        #define VECTOR_NUMBER_SCI1_ERI ((IRQn_Type) 7) /* SCI1 ERI (Receive error) */
        #define SCI1_ERI_IRQn          ((IRQn_Type) 7) /* SCI1 ERI (Receive error) */
        #define VECTOR_NUMBER_GPT0_COUNTER_OVERFLOW ((IRQn_Type) 8) /* GPT0 COUNTER OVERFLOW (Overflow) */
        #define GPT0_COUNTER_OVERFLOW_IRQn          ((IRQn_Type) 8) /* GPT0 COUNTER OVERFLOW (Overflow) */
        #define VECTOR_NUMBER_GPT0_COUNTER_UNDERFLOW ((IRQn_Type) 9) /* GPT0 COUNTER UNDERFLOW (Underflow) */
        #define GPT0_COUNTER_UNDERFLOW_IRQn          ((IRQn_Type) 9) /* GPT0 COUNTER UNDERFLOW (Underflow) */
        #define VECTOR_NUMBER_ADC12_CALEND0 ((IRQn_Type) 10) /* ADC CALEND0 (End of calibration of A/D converter unit 0) */
        #define ADC12_CALEND0_IRQn          ((IRQn_Type) 10) /* ADC CALEND0 (End of calibration of A/D converter unit 0) */
        #define VECTOR_NUMBER_ADC12_CALEND1 ((IRQn_Type) 11) /* ADC CALEND1 (End of calibration of A/D converter unit 1) */
        #define ADC12_CALEND1_IRQn          ((IRQn_Type) 11) /* ADC CALEND1 (End of calibration of A/D converter unit 1) */
        #define VECTOR_NUMBER_ADC12_ADI0 ((IRQn_Type) 12) /* ADC ADI0 (End of A/D scanning operation(Gr.0)) */
        #define ADC12_ADI0_IRQn          ((IRQn_Type) 12) /* ADC ADI0 (End of A/D scanning operation(Gr.0)) */
        #define VECTOR_NUMBER_ADC12_ADI1 ((IRQn_Type) 13) /* ADC ADI1 (End of A/D scanning operation(Gr.1)) */
        #define ADC12_ADI1_IRQn          ((IRQn_Type) 13) /* ADC ADI1 (End of A/D scanning operation(Gr.1)) */
        #define VECTOR_NUMBER_GPT4_CAPTURE_COMPARE_B ((IRQn_Type) 14) /* GPT4 CAPTURE COMPARE B (Capture/Compare match B) */
        #define GPT4_CAPTURE_COMPARE_B_IRQn          ((IRQn_Type) 14) /* GPT4 CAPTURE COMPARE B (Capture/Compare match B) */
        #define VECTOR_NUMBER_GPT5_CAPTURE_COMPARE_A ((IRQn_Type) 15) /* GPT5 CAPTURE COMPARE A (Capture/Compare match A) */
        #define GPT5_CAPTURE_COMPARE_A_IRQn          ((IRQn_Type) 15) /* GPT5 CAPTURE COMPARE A (Capture/Compare match A) */
        #define VECTOR_NUMBER_GPT5_CAPTURE_COMPARE_B ((IRQn_Type) 16) /* GPT5 CAPTURE COMPARE B (Capture/Compare match B) */
        #define GPT5_CAPTURE_COMPARE_B_IRQn          ((IRQn_Type) 16) /* GPT5 CAPTURE COMPARE B (Capture/Compare match B) */
        #ifdef __cplusplus
        }
        #endif
        #endif /* VECTOR_DATA_H */