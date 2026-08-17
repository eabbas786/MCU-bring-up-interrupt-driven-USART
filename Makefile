TARGET = out.elf
SRC_FILES = vector_table.c main.c 

LINKER_FILE = linker.ld
CPU = cortex-m4
MCU = STM32F446RE

CC = arm-none-eabi-gcc
CFLAGS = -Wall -Werror -Wextra -g
OBJECTS = $(SRC_FILES:.c=.o)
ifeq ($(shell echo "Windows"), "Windows")
	TARGET := $(TARGET).exe
	DEL = del
else
	DEL = rm
endif

$(TARGET): $(OBJECTS)
	$(CC) -T $(LINKER_FILE) -D$(MCU) -nostdlib -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -mcpu=$(CPU) -D$(MCU) -mthumb -o $@ -c $<

clean:
	$(DEL) $(TARGET) $(OBJECTS)