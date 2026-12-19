#ifndef STM32F446RE_H
#define STM32F446RE_H

#define CORTEX_M4PLUS_PERIPHERALS 0xE0000000

#define PERIPHERAL_START_ADDR 0x40000000

#define APB1 0x40000000

#define APB2 0x40010000

#define AHB1 0x40020000

#define AHB2 0x50000000

#define AHB3 0x60000000

#define RCC (AHB1 + 0x3800)

#define Flash_Interface 0x40023C00

#define Cortex_M4_Internal 0xE0000000


//Flash_ACR for configuring number of wait states
#define Flash_ACR _REG_PTR32(Flash_Interface + 0x00)


// Clock control register
#define RCC_CR _REG_PTR32(RCC + 0x0)
#define PLLSAIRDY 29
#define PLLSAION 28
#define PLLI2SRDY 27
#define PLLI2SON 26
#define PLLRDY 25
#define PLLON 24
#define CSSON 19
#define HSEBYP 18
#define HSERDY 17
#define HSEON 16
#define HSICAL 15
#define HSITRIM 7
#define HSIRDY 1
#define HSION 0


// PLL CFGR register
#define RCC_PLL_CFGR _REG_PTR32(RCC + 0x04)
#define PLLM0 0
#define PLLM1 1
#define PLLM2 2
#define PLLM3 3
#define PLLM4 4
#define PLLM5 5
#define PLLN0 6
#define PLLN1 7
#define PLLN2 8
#define PLLN3 9
#define PLLN4 10
#define PLLN5 11
#define PLLN6 12
#define PLLN7 13
#define PLLN8 14
#define PLLP0 16
#define PLLP1 17
#define PLLSRC 22
#define PLLQ0 24
#define PLLQ1 25
#define PLLQ2 26
#define PLLQ3 27
#define PLLR0 28
#define PLLR1 29
#define PLLR2 30


// Clock configuration register
#define RCC_CFGR _REG_PTR32(RCC + 0x08)
#define MCO2 31
#define MCO2PRE 29
#define MCO1PRE 26
#define MCO1 22
#define RTCPRE 20
#define PPRE2 13
#define PPRE1 10
#define HPRE 4
#define SWS 3
#define SW1 1
#define SW0 0

// For enabling AHB clock to the GPIO ports
#define RCC_AHB1ENR _REG_PTR32(RCC + 0x30)
#define GPIOHEN 7
#define GPIOGEN 6
#define GPIOFEN 5
#define GPIOEEN 4
#define GPIODEN 3
#define GPIOCEN 2
#define GPIOBEN 1
#define GPIOAEN 0

// APB1 Peripheral Clock Enable Register
#define RCC_APB1ENR _REG_PTR32(RCC + 0x40)
#define DACEN 29
#define PWREN 28
#define CECEN 27
#define CAN2EN 26
#define CAN1EN 25
#define FMPI2C1EN 24
#define I2C3EN 23
#define I2C2EN 22
#define I2C1EN 21
#define UART5EN 20
#define UART4EN 19
#define USART3EN 18
#define USART2EN 17
#define SPDIFRXEN 16
#define SPI3EN 15
#define SPI2EN 14
#define WWDGEN 11
#define TIM14EN 8
#define TIM13EN 7
#define TIM12EN 6
#define TIM7EN 5
#define TIM6EN 4
#define TIM5EN 3
#define TIM4EN 2
#define TIM3EN 1
#define TIM2EN 0

// APB2 Peripheral Clock Enabler
#define RCC_APB2ENR _REG_PTR32(RCC + 0x40)
#define SAI2EN 23
#define SAI1EN 22
#define TIM11EN 18
#define TIM10EN 17
#define TIM9EN 16
#define SYSCFGEN 14
#define SPI4EN 13
#define SPI1EN 12
#define SDIOEN 11
#define ADC3EN 10
#define ADC2EN 9
#define ADC1en 8
#define USART6EN 5
#define USART1EN 4
#define TIM8EN 1
#define TIM1EN 0

// Used in GPIOx_MODER registers to assign bit pairs
#define MODER0_0 0
#define MODER0_1 1
#define MODER1_0 2
#define MODER1_1 3
#define MODER2_0 4
#define MODER2_1 5
#define MODER3_0 6
#define MODER3_1 7
#define MODER4_0 8
#define MODER4_1 9
#define MODER5_0 10
#define MODER5_1 11
#define MODER6_0 12
#define MODER6_1 13
#define MODER7_0 14
#define MODER7_1 15
#define MODER8_0 16
#define MODER8_1 17
#define MODER9_0 18
#define MODER9_1 19
#define MODER10_0 20
#define MODER10_1 21
#define MODER11_0 22
#define MODER11_1 23
#define MODER12_0 24
#define MODER12_1 25
#define MODER13_0 26
#define MODER13_1 27
#define MODER14_0 28
#define MODER14_1 29
#define MODER15_0 30
#define MODER15_1 31


// used in GPIOx_ODR register to set value to GPIO pin
#define OTYPER0 0
#define OTYPER1 1
#define OTYPER2 2
#define OTYPER3 3
#define OTYPER4 4
#define OTYPER5 5
#define OTYPER6 6
#define OTYPER7 7
#define OTYPER8 8
#define OTYPER9 9
#define OTYPER10 10
#define OTYPER11 11
#define OTYPER12 12
#define OTYPER13 13
#define OTYPER14 14
#define OTYPER15 15


// used in GPIOx_ODR register to set value to GPIO pin
#define ODR0 0
#define ODR1 1
#define ODR2 2
#define ODR3 3
#define ODR4 4
#define ODR5 5
#define ODR6 6
#define ODR7 7
#define ODR8 8
#define ODR9 9
#define ODR10 10
#define ODR11 11
#define ODR12 12
#define ODR13 13
#define ODR14 14
#define ODR15 15


// Used in GPIOx_OSPEEDER registers to assign bit pairs
#define OSPEEDER0_0 0
#define OSPEEDER0_1 1
#define OSPEEDER1_0 2
#define OSPEEDER1_1 3
#define OSPEEDER2_0 4
#define OSPEEDER2_1 5
#define OSPEEDER3_0 6
#define OSPEEDER3_1 7
#define OSPEEDER4_0 8
#define OSPEEDER4_1 9
#define OSPEEDER5_0 10
#define OSPEEDER5_1 11
#define OSPEEDER6_0 12
#define OSPEEDER6_1 13
#define OSPEEDER7_0 14
#define OSPEEDER7_1 15
#define OSPEEDER8_0 16
#define OSPEEDER8_1 17
#define OSPEEDER9_0 18
#define OSPEEDER9_1 19
#define OSPEEDER10_0 20
#define OSPEEDER10_1 21
#define OSPEEDER11_0 22
#define OSPEEDER11_1 23
#define OSPEEDER12_0 24
#define OSPEEDER12_1 25
#define OSPEEDER13_0 26
#define OSPEEDER13_1 27
#define OSPEEDER14_0 28
#define OSPEEDER14_1 29
#define OSPEEDER15_0 30
#define OSPEEDER15_1 31


// Used in GPIOx_OSPEEDER registers to assign bit pairs
#define PUPDR0_0 0
#define PUPDR0_1 1
#define PUPDR1_0 2
#define PUPDR1_1 3
#define PUPDR2_0 4
#define PUPDR2_1 5
#define PUPDR3_0 6
#define PUPDR3_1 7
#define PUPDR4_0 8
#define PUPDR4_1 9
#define PUPDR5_0 10
#define PUPDR5_1 11
#define PUPDR6_0 12
#define PUPDR6_1 13
#define PUPDR7_0 14
#define PUPDR7_1 15
#define PUPDR8_0 16
#define PUPDR8_1 17
#define PUPDR9_0 18
#define PUPDR9_1 19
#define PUPDR10_0 20
#define PUPDR10_1 21
#define PUPDR11_0 22
#define PUPDR11_1 23
#define PUPDR12_0 24
#define PUPDR12_1 25
#define PUPDR13_0 26
#define PUPDR13_1 27
#define PUPDR14_0 28
#define PUPDR14_1 29
#define PUPDR15_0 30
#define PUPDR15_1 31


#define AFRL0 0
#define AFRL1 4
#define AFRL2 8
#define AFRL3 12
#define AFRL4 16
#define AFRL5 20
#define AFRL6 24
#define AFRL7 28

#define AFRH8 0
#define AFRH9 4
#define AFRH10 8
#define AFRH11 12
#define AFRH12 16
#define AFRH13 20
#define AFRH14 24
#define AFRH15 28




// GPIOA registers
#define GPIOA (AHB1 + 0x0)
#define GPIOA_MODER _REG_PTR32(GPIOA + 0x0)
#define GPIOA_OTYPER _REG_PTR32(GPIOA + 0x04)
#define GPIOA_OSPEEDER _REG_PTR32(GPIOA + 0x08)
#define GPIOA_PUPDR _REG_PTR32(GPIOA + 0x0c)
#define GPIOA_IDR _REG_PTR32(GPIOA + 0x10)
#define GPIOA_ODR _REG_PTR32(GPIOA + 0x14)
#define GPIOA_BSSR _REG_PTR32(GPIOA + 0x18)
#define GPIOA_LCKR _REG_PTR32(GPIOA + 0x1c)
#define GPIOA_AFRL _REG_PTR32(GPIOA + 0x20)
#define GPIOA_AFRH _REG_PTR32(GPIOA + 0x24)





// Define Timer registers and offsets
#define TIM2 (APB1 + 0x0)
#define TIM2_CR1 _REG_PTR32(TIM2 + 0x0)
#define TIM2_SR _REG_PTR32(TIM2 + 0x10)
#define TIM_SR_UIF 0 
#define TIM2_CNT _REG_PTR32(TIM2 + 0x24)
#define TIM2_PSC _REG_PTR32(TIM2 + 0x28)
#define TIM2_ARR _REG_PTR32(TIM2 + 0x2c)


#define TIM3 (APB1 + 0x400)
#define TIM3_CR1 _REG_PTR32(TIM3 + 0x0)
#define TIM3_SR _REG_PTR32(TIM3 + 0x10)
#define TIM3_SR_UIF 0 
#define TIM3_EGR _REG_PTR32(TIM3 + 0x14)
#define TIM3_CCMR1 _REG_PTR32(TIM3 + 0x18)
#define UG 0
#define OC1PE 3
#define OC1M 4
#define TIM3_CCER _REG_PTR32(TIM3 + 0x20)
#define CC1E 0
#define TIM3_CNT _REG_PTR32(TIM3 + 0x24)
#define TIM3_PSC _REG_PTR32(TIM3 + 0x28)
#define TIM3_ARR _REG_PTR32(TIM3 + 0x2c)
#define TIM3_CCR1 _REG_PTR32(TIM3 + 0x34)


// USART2 definitions
#define USART2 (APB1 + 0x4400)
#define USART2_BRR _REG_PTR32(USART2 + 0x08)
#define USART2_CR1 _REG_PTR32(USART2 + 0x0C)
#define UE 13
#define TE 3
#define RE 2
#define USART2_SR _REG_PTR32(USART2 + 0x00)
#define TXE 7
#define TC 6
#define RXNE 5
#define ORE 3
#define USART2_RXNEIE 5
#define USART2_DR _REG_PTR32(USART2 + 0x04)


// Interrupts
#define NVIC (Cortex_M4_Internal + 0xE100)
#define NVIC_ISER0 _REG_PTR32(NVIC + 0)
#define NVIC_ISER1 _REG_PTR32(NVIC + 0x04)  // For interrupts 32 to 63 (USART2 bit 6)
#define NVIC_ISER2 _REG_PTR32(NVIC + 0x08)
#define NVIC_ISER3 _REG_PTR32(NVIC + 0x0C)



#define IRQ_USART2 6        // Interrupt 38 so bit 6 of NVIC_ISER1









#endif