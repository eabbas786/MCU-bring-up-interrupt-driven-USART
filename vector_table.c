#define TABLE_SIZE 113
#define RAM_START 0x20000000
#define RAM_SIZE 131072

#include <stdint.h>
#include "stm32.h"
#include "main.h"
#include "vector_table.h"

// Variables defined in linker file
extern unsigned int _DATA_FLASH_START, _DATA_RAM_START, _DATA_RAM_END, _BSS_START, _BSS_END;

void reset() {
    // Define pointers to point to these addresses
    const unsigned int *data_flash_s = &_DATA_FLASH_START;
    unsigned int *data_ram_s = &_DATA_RAM_START;
    const unsigned int *data_ram_e = &_DATA_RAM_END;

    // Copy .data from Flash to RAM
    for (int i = 0; i < data_ram_e - data_ram_s; i++) {
        data_ram_s[i] = data_flash_s[i];
        //*(data_ram_s + i) = *(data_flash_s + i)
    }


    unsigned int *bss_s = &_BSS_START;
    const unsigned int *bss_e = &_BSS_END;

    // Zero out .bss data
    for (int i = 0; i < bss_e - bss_s; i++) {
        bss_s[i] = 0;
    }

    // Start main program
    main();

    // Catch any accidental main returns with infinite loop
    while(1); 
}

void default_handler(){
    while(1);
}

// Declare all available interrupt handlers but assign them to the default handler
void nmi_handler(void)__attribute__((weak, alias("default_handler")));
void hard_fault_handler(void)__attribute__((weak, alias("default_handler")));
void mem_manage_handler(void)__attribute__((weak, alias("default_handler")));
void bus_fault_handler(void)__attribute__((weak, alias("default_handler")));
void usage_fault_handler(void)__attribute__((weak, alias("default_handler")));
void svc_handler(void)__attribute__((weak, alias("default_handler")));
void debug_monitor_handler(void)__attribute__((weak, alias("default_handler")));
void pendsv_handler(void)__attribute__((weak, alias("default_handler")));
void systick_handler(void)__attribute__((weak, alias("default_handler")));
void wwdg_handler(void)__attribute__((weak, alias("default_handler")));
void pvd_handler(void)__attribute__((weak, alias("default_handler")));
void tamp_stamp_handler(void)__attribute__((weak, alias("default_handler")));
void rtc_wkup_handler(void)__attribute__((weak, alias("default_handler")));
void flash_handler(void)__attribute__((weak, alias("default_handler")));
void rcc_crs_handler(void)__attribute__((weak, alias("default_handler")));
void exti_0_handler(void)__attribute__((weak, alias("default_handler")));
void exti_1_handler(void)__attribute__((weak, alias("default_handler")));
void exti_2_handler(void)__attribute__((weak, alias("default_handler")));
void exti_3_handler(void)__attribute__((weak, alias("default_handler")));
void exti_4_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_0_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_1_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_2_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_3_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_4_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_5_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream_6_handler(void)__attribute__((weak, alias("default_handler")));
void adc_handler(void)__attribute__((weak, alias("default_handler")));
void can1_tx_handler(void)__attribute__((weak, alias("default_handler")));
void can1_rx0_handler(void)__attribute__((weak, alias("default_handler")));
void can1_rx1_handler(void)__attribute__((weak, alias("default_handler")));
void can1_sce_handler(void)__attribute__((weak, alias("default_handler")));
void exti_9_5_handler(void)__attribute__((weak, alias("default_handler")));
void tim1_brk_tim9_handler(void)__attribute__((weak, alias("default_handler")));
void tim1_up_tim10_handler(void)__attribute__((weak, alias("default_handler")));
void tim1_trg_com_tim11_handler(void)__attribute__((weak, alias("default_handler")));
void tim1_cc_handler(void)__attribute__((weak, alias("default_handler")));
void tim2_handler(void)__attribute__((weak, alias("default_handler")));
void tim3_handler(void)__attribute__((weak, alias("default_handler")));
void tim4_handler(void)__attribute__((weak, alias("default_handler")));
void i2c1_ev_handler(void)__attribute__((weak, alias("default_handler")));
void i2c1_er_handler(void)__attribute__((weak, alias("default_handler")));
void i2c2_ev_handler(void)__attribute__((weak, alias("default_handler")));
void i2c2_er_handler(void)__attribute__((weak, alias("default_handler")));
void spi1_handler(void)__attribute__((weak, alias("default_handler")));
void spi2_handler(void)__attribute__((weak, alias("default_handler")));
void usart1_handler(void)__attribute__((weak, alias("default_handler")));
void usart2_handler(void)__attribute__((weak, alias("default_handler")));
void usart3_handler(void)__attribute__((weak, alias("default_handler")));
void exiti_15_10_handler(void)__attribute__((weak, alias("default_handler")));
void rtc_alarm_handler(void)__attribute__((weak, alias("default_handler")));
void otg_fs_wkup_handler(void)__attribute__((weak, alias("default_handler")));
void tim8_brk_tim12_handler(void)__attribute__((weak, alias("default_handler")));
void tim8_up_tim13_handler(void)__attribute__((weak, alias("default_handler")));
void tim8_trg_com_tim14_handler(void)__attribute__((weak, alias("default_handler")));
void tim8_cc_handler(void)__attribute__((weak, alias("default_handler")));
void dma1_stream7_handler(void)__attribute__((weak, alias("default_handler")));
void fmc_handler(void)__attribute__((weak, alias("default_handler")));
void sdio_handler(void)__attribute__((weak, alias("default_handler")));
void tim5_handler(void)__attribute__((weak, alias("default_handler")));
void spi3_handler(void)__attribute__((weak, alias("default_handler")));
void uart4_handler(void)__attribute__((weak, alias("default_handler")));
void uart5_handler(void)__attribute__((weak, alias("default_handler")));
void tim6_dac_handler(void)__attribute__((weak, alias("default_handler")));
void tim7_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_0_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_1_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_2_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_3_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_4_handler(void)__attribute__((weak, alias("default_handler")));
void can2_tx_handler(void)__attribute__((weak, alias("default_handler")));
void can2_rx0_handler(void)__attribute__((weak, alias("default_handler")));
void can2_rx1_handler(void)__attribute__((weak, alias("default_handler")));
void can2_sce_handler(void)__attribute__((weak, alias("default_handler")));
void otg_fs_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_5_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_6_handler(void)__attribute__((weak, alias("default_handler")));
void dma2_stream_7_handler(void)__attribute__((weak, alias("default_handler")));
void usart6_handler(void)__attribute__((weak, alias("default_handler")));
void i2c3_ev_handler(void)__attribute__((weak, alias("default_handler")));
void i2c3_er_handler(void)__attribute__((weak, alias("default_handler")));
void otgs_hs_ep1_out_handler(void)__attribute__((weak, alias("default_handler")));
void otgs_hs_ep1_in_handler(void)__attribute__((weak, alias("default_handler")));
void otgs_hs_wkup_handler(void)__attribute__((weak, alias("default_handler")));
void otgs_hs_handler(void)__attribute__((weak, alias("default_handler")));
void dcmi_handler(void)__attribute__((weak, alias("default_handler")));
void fpu_handler(void)__attribute__((weak, alias("default_handler")));
void spi4_handler(void)__attribute__((weak, alias("default_handler")));
void sai1_handler(void)__attribute__((weak, alias("default_handler")));
void sai2_handler(void)__attribute__((weak, alias("default_handler")));
void quad_spi_handler(void)__attribute__((weak, alias("default_handler")));
void hdmi_cec_handler(void)__attribute__((weak, alias("default_handler")));
void spdif_rx_handler(void)__attribute__((weak, alias("default_handler")));
void fmpi2c1_ev_handler(void)__attribute__((weak, alias("default_handler")));
void fmpi2c1_err_handler(void)__attribute__((weak, alias("default_handler")));


const volatile uint32_t vector_table[TABLE_SIZE] __attribute__((section(".isr_vector"))) = {
    RAM_START + RAM_SIZE, // initial stack pointer (top of the ram)
    (uint32_t)&reset,
    (uint32_t)&nmi_handler,
    (uint32_t)&hard_fault_handler,
    (uint32_t)&mem_manage_handler,
    (uint32_t)&bus_fault_handler,
    (uint32_t)&usage_fault_handler,
    0,
    0,
    0,
    0,
    (uint32_t)&svc_handler,
    (uint32_t)&debug_monitor_handler,
    0,
    (uint32_t)&pendsv_handler,
    (uint32_t)&systick_handler,
    (uint32_t)&wwdg_handler,
    (uint32_t)&pvd_handler,
    (uint32_t)&tamp_stamp_handler,
    (uint32_t)&rtc_wkup_handler,
    (uint32_t)&flash_handler,
    (uint32_t)&rcc_crs_handler,
    (uint32_t)&exti_0_handler,
    (uint32_t)&exti_1_handler,
    (uint32_t)&exti_2_handler,
    (uint32_t)&exti_3_handler,
    (uint32_t)&exti_4_handler,
    (uint32_t)&dma1_stream_0_handler,
    (uint32_t)&dma1_stream_1_handler,
    (uint32_t)&dma1_stream_2_handler,
    (uint32_t)&dma1_stream_3_handler,
    (uint32_t)&dma1_stream_4_handler,
    (uint32_t)&dma1_stream_5_handler,
    (uint32_t)&dma1_stream_6_handler,
    (uint32_t)&adc_handler,
    (uint32_t)&can1_tx_handler,
    (uint32_t)&can1_rx0_handler,
    (uint32_t)&can1_rx1_handler,
    (uint32_t)&can1_sce_handler,
    (uint32_t)&exti_9_5_handler,
    (uint32_t)&tim1_brk_tim9_handler,
    (uint32_t)&tim1_up_tim10_handler,
    (uint32_t)&tim1_trg_com_tim11_handler,
    (uint32_t)&tim1_cc_handler,
    (uint32_t)&tim2_handler,
    (uint32_t)&tim3_handler,
    (uint32_t)&tim4_handler,
    (uint32_t)&i2c1_ev_handler,
    (uint32_t)&i2c1_er_handler,
    (uint32_t)&i2c2_ev_handler,
    (uint32_t)&i2c2_er_handler,
    (uint32_t)&spi1_handler,
    (uint32_t)&spi2_handler,
    (uint32_t)&usart1_handler,
    (uint32_t)&usart2_handler,
    (uint32_t)&usart3_handler,
    (uint32_t)&exiti_15_10_handler,
    (uint32_t)&rtc_alarm_handler,
    (uint32_t)&otg_fs_wkup_handler,
    (uint32_t)&tim8_brk_tim12_handler,
    (uint32_t)&tim8_up_tim13_handler,
    (uint32_t)&tim8_trg_com_tim14_handler,
    (uint32_t)&tim8_cc_handler,
    (uint32_t)&dma1_stream7_handler,
    (uint32_t)&fmc_handler,
    (uint32_t)&sdio_handler,
    (uint32_t)&tim5_handler,
    (uint32_t)&spi3_handler,
    (uint32_t)&uart4_handler,
    (uint32_t)&uart5_handler,
    (uint32_t)&tim6_dac_handler,
    (uint32_t)&tim7_handler,
    (uint32_t)&dma2_stream_0_handler,
    (uint32_t)&dma2_stream_1_handler,
    (uint32_t)&dma2_stream_2_handler,
    (uint32_t)&dma2_stream_3_handler,
    (uint32_t)&dma2_stream_4_handler,
    0,
    0,
    (uint32_t)&can2_tx_handler,
    (uint32_t)&can2_rx0_handler,
    (uint32_t)&can2_rx1_handler,
    (uint32_t)&can2_sce_handler,
    (uint32_t)&otg_fs_handler,
    (uint32_t)&dma2_stream_5_handler,
    (uint32_t)&dma2_stream_6_handler,
    (uint32_t)&dma2_stream_7_handler,
    (uint32_t)&usart6_handler,
    (uint32_t)&i2c3_ev_handler,
    (uint32_t)&i2c3_er_handler,
    (uint32_t)&otgs_hs_ep1_out_handler,
    (uint32_t)&otgs_hs_ep1_in_handler,
    (uint32_t)&otgs_hs_wkup_handler,
    (uint32_t)&otgs_hs_handler,
    (uint32_t)&dcmi_handler,
    0,
    0,
    (uint32_t)&fpu_handler,
    0,
    0,
    (uint32_t)&spi4_handler,
    0,
    0,
    (uint32_t)&sai1_handler,
    0,
    0,
    0,
    (uint32_t)&sai2_handler,
    (uint32_t)&quad_spi_handler,
    (uint32_t)&hdmi_cec_handler,
    (uint32_t)&spdif_rx_handler,
    (uint32_t)&fmpi2c1_ev_handler,
    (uint32_t)&fmpi2c1_err_handler
};
