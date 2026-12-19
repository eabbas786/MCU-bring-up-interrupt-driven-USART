#include "stm32.h"

#include <stdint.h>

void init_system_clock() {

    //Set wait states
    Flash_ACR |= 0b011; // three wait states

    // Turn the HSI by setting the HSION bit to 1
    RCC_CR |= (1 << HSION);

    // Wait until the HSIRDY flag is set (HSI RC is stable)
    while(!(RCC_CR & (1 << HSIRDY))); // While HSIRDY bit is 0, wait

    // Confgure PLL as the system clock using HSI as the input source
    RCC_PLL_CFGR &= ~(1 << PLLSRC); // Set PLLSRC to 0 so HSI clock is selected as clock entry

    // Set VOC input frequency to be 2MHz
    RCC_PLL_CFGR &= ~0x3F; // Reset PLL_CFGR PLLM (bits 0-5) 111111
    RCC_PLL_CFGR |= 8; // PLLM3 = bit3 -> 0b100 -> 8 so M=8 and
                                 // F=f.VCO.in = 16MHz / 8 = 2MHz

    // Now calculate VOC output frequency 1FF
    // 0b111111111 -> left shift 6
    // 0b111111111000000 -> 0x7FC0

    RCC_PLL_CFGR &= ~0x7FC0; // Reset PLLN (bits 6-14) 0b0111111111000000    0b1000000000111111
    RCC_PLL_CFGR |= (200 << PLLN0);   // Define f.VCO.out N = 100
                                     // f.VCO.in * 200 = 400MHz


    // Define P using PLLP (division factor for main system clock); 
    // cannot exceed 180 MHz 
    RCC_PLL_CFGR &= ~(1 << PLLP1);                  // Set bits (16-17) 
    RCC_PLL_CFGR |= (1 << PLLP0);                   // PLLP = 0b01 so P = 4
                                                   // PLLP output clock = f.VCO.out / P = 100 MHz


    //GPIOA_ODR |= (1 << ODR5);
    // Enable main PLL
    RCC_CR |= (1 << PLLON); // Set PLL as ON

   

    // Wait until Main PLL clock is ready
    while(!(RCC_CR & (1 << PLLRDY))); // While PLLRDY is not set to 1 in RCC_CR

   

    // Reset bits
    RCC_CFGR &= ~(0xF << HPRE);                   
    RCC_CFGR &= ~(0x7 << PPRE1);
    RCC_CFGR &= ~(0x7 << PPRE2); // (0b111) -> 0b1110000000000000 -> 0x000

    //(0b1000 << HPRE)  //AHB divider:  100MHz / 1 = 100 MHz
    RCC_CFGR |= (0b101 << PPRE1)  |                //APB1 divider: /4 = 25 <= 45 MHz
                (0b100 << PPRE2);                 //APB2 divider: /2 = 50 <= 90 MHz

    // GPIOA_ODR |= (1 << ODR5);
               
    RCC_CFGR = (RCC_CFGR | (1 << SW1)) & ~(1 << SW0);   //Switch to PLL clock source 0b10

    // Wait for clock source to be correctly selected
    while (!(RCC_CFGR & (1 << SW1)) || (RCC_CFGR & (1 << SW0))); //While SW0 is 1 and/ or SW1 is 0

}

void init_timer() {

    // Enable Tim2 Clock
    RCC_APB1ENR |= (1 << TIM2EN);


    // Set PSC such that 1MHz is frequency of timer2
    // counter clock frequency CK_CNT = fck_psc / (PSC[15:0] + 1)
    // APB1 recieves a frequency of 25 MHz
    // Set PSC to 24 MHz
    TIM2_PSC = 24; // Period = 1 / f = 1 / 1MHz = 1 so timer increments every micro second

    // Modify ARR so counter counts from 1-1000 so timer increments every 1 ms
    TIM2_ARR = 999;

    // Enable the counter
    TIM2_CR1 = 1;


}


void delay(uint32_t ms) {
    // causes a delay of ms seconds
    
    for (uint32_t i = 0; i <= ms; i++) {

        // Clear the counter
        TIM2_CNT = 0;

        // wait for update so can reset (will take 1 ms)
        // each count increment takes 1us so 1000 counts = 1000us = 1 ms
        while(!(TIM2_SR & (1 << TIM_SR_UIF)));
    
        // Reset UIF
        TIM2_SR &= ~(1 << TIM_SR_UIF);
    }

}

void pwm() {
    // Enable Tim3 
    RCC_APB1ENR |= (1 << TIM3EN);


    // Set PA6 to Alternate function mode: 10. AF Code is AF2
    GPIOA_MODER = (GPIOA_MODER | (1 << MODER6_1)) & ~(1 << MODER6_0);

    // Set AFRL register to AF2 (Timer 3, channel 1) to configure timer for PA6
    GPIOA_AFRL |= (0b0010 << AFRL6);

    // Set PSC such that 100 KHz (0.1 MHz) is frequency of timer3
    // counter clock frequency CK_CNT = fck_psc / (PSC[15:0] + 1)
    // APB1 recieves a frequency of 25 MHz
    // Set PSC to 249 MHz
    TIM3_PSC = 249; // Period = 1 / f = 1 / 0.1MHz = 10 us 

    // Set max counter value
    TIM3_ARR = 255;

    // Set duty cycle (the value to be compared to the counter), using CCR1
    TIM3_CCR1 = (TIM3_ARR * 3) / 4; // 75% duty cycle

    // Configure output compare mode to PWM for channel 1
    TIM3_CCMR1 |= (0b110 << OC1M);

    // Set preloaded bit, so CCR1 preload value gets preloaded at each update event
    TIM3_CCMR1 |= (1 << OC1PE);

    // Enable capture mode so counter value can be captured/ compared in the input pin
    TIM3_CCER |= (1 << CC1E);

    // Reset timer
    TIM3_CNT = 0;

    // Reinitialize the counters and update the register
    TIM3_EGR = 1;

    // Enable the counter
    TIM3_CR1 = 1;

}

void init_usart2() {

    // Enable USART2 clock
    RCC_APB1ENR |= (1 << USART2EN);

    // Set PA2 and PA3 to alternate function mode (10)
    GPIOA_MODER = (GPIOA_MODER | (1 << MODER2_1)) & ~(1 << MODER2_0);
    GPIOA_MODER = (GPIOA_MODER | (1 << MODER3_1)) & ~(1 << MODER3_0);


    // Select USART_TX for PA2 and USART_RX for PA3 (AF7)
    GPIOA_AFRL |= (0b0111 << AFRL2);
    GPIOA_AFRL |= (0b0111 << AFRL3);

    // Use default 16 bit oversampling rate 
    // BRR = (APB1 freq) / baudrate
    // 25 MHz / 9600
    USART2_BRR = 2604;


    // USART2 Interrupt Logic
    // Enable USART2 Interrupts in NVIC
    NVIC_ISER1 |= (1 << IRQ_USART2);

    // Enable RXNE Interrupt for USART
    USART2_CR1 |= (1 << USART2_RXNEIE);

    // Enable transmitter, receiever, and USART
    USART2_CR1 |= (1 << TE) | (1 << RE) | (1 << UE);

} 

void send_usart2(uint8_t data) {
    // Wait until previous transmission has been completed
    while(!((USART2_SR) & (1 << TXE)));

    USART2_DR = data; // Write data to be transmitted to DR

}

void send_buf_usart2(uint8_t len, char* buf) {
    for (int i = 0; i < len; i++) {
        // Type cast data to unint8
        send_usart2(*(uint8_t*) buf++);
    }

    //while (len-- > 0) 
}


uint8_t recv_usart2() {
    // Wait until read register is not empty
    while (!(USART2_SR & (1 << RXNE))); 

    return USART2_DR;
}

void usart2_handler() {
    if (USART2_SR & ((1 << ORE) | (1 << RXNE))) {
        // Interrupt enabled
        // Read data
        uint8_t data = USART2_DR;

        // Send message 
        char string[] = "You entered: ";
        send_buf_usart2(sizeof(string) / sizeof(string[0]), string);

        send_usart2(data);

        send_usart2('\r');
        send_usart2('\n');
    }
}

int main() {

    // Change the system clock
    init_system_clock();

    // Enable GPIOA clock by setting its bit to 1
    RCC_AHB1ENR |= (1 << GPIOAEN);
    
    

    // Set timer
    init_timer();

    // Initialize usart2
    init_usart2();

    // Set pwm
    //pwm();



    // Set PA5 to general purpose output 0x00000400  (01)
    // 1: 0001
    // 2: 0010  3: 0011
    //    0100     ~1000 => 11110111
    // GPIOA_MODER | 0101 => sets bit 0 and 2 to 1   
    GPIOA_MODER = (GPIOA_MODER | (1 << MODER5_0)) & ~(1 << MODER5_1);

    // Configure output type for PA5 to be push-pull i.e, bit 5 = 0
    GPIOA_OTYPER &= ~(1 << OTYPER5);

    // Set speed of GPIO PA5, bits [10:11] to high speed (10)
    GPIOA_OSPEEDER = (GPIOA_OSPEEDER | (1 << OSPEEDER5_1)) & ~(1 << OSPEEDER5_0);

    // Set GPIO pull-up/pull_down resistor to no pull-up, pull-down (00)
    GPIOA_PUPDR &= ~((1 << PUPDR5_0) | (1 << PUPDR5_1));


    // while (1)
    // {
    //     if (TIM3_CR1 & 1)
    //         GPIOA_ODR |= (1 << 5);
    //     else
    //         GPIOA_ODR &= ~(1 << 5);
    // }

    // while (1)
    // {
    //     if (TIM3_CNT >= 128)
    //         GPIOA_ODR |= (1 << 5);
    //     else
    //         GPIOA_ODR &= ~(1 << 5);
    // }


    //Loop for blinking LED 
    while (1) {
        // Set pin
        GPIOA_ODR |= (1 << ODR5);

        // recv_usart2();
        // // uint8_t data = 'A';
        // //send_usart2(data);

        // char buff[] = "Hello Elsa! ";
        // uint8_t len = 13;
        // send_buf_usart2(len, buff);

        delay(1000); // delay by 1 second
        

        // Reset pin
        GPIOA_ODR &= ~(1 << ODR5);

        delay(1000); //delay by 1 second



        // for (uint32_t i = 0; i < 0xFFFFF; i++) {
        //     // Delay for a while
        //     asm("");
        // }


    }

    

    return 0;
}