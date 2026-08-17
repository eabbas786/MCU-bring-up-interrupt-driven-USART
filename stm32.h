#ifndef STM32_H
#define STM32_H

#include <stdint.h>

#define _REG_PTR32(mem_addr) (*(volatile uint32_t *)(mem_addr))
#define _REG_PTR16(mem_addr) (*(volatile uint16_t *)(mem_addr))

#include "stm32f446re.h"







#endif