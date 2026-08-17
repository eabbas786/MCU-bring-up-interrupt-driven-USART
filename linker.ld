MEMORY {
    FLASH (rx): ORIGIN = 0x08000000, LENGTH = 512K
    RAM (rwx): ORIGIN = 0x20000000, LENGTH = 128K
}

ENTRY(reset)

SECTIONS
{
    .isr_vector : {
        *(.isr_vector)
    } > FLASH

    .text : {
        *(.text)
        *(.text*) /* Include all sections with text in name */
    } > FLASH /* Read only memory*/

    .data : {
        _DATA_RAM_START = .; /* The period represents current address */

        *(.data)
        *(.data*)

        _DATA_RAM_END = .;

    } > RAM AT > FLASH /* Loaded from Flash, used in RAM */

    _DATA_FLASH_START = LOADADDR(.data);

    .bss : {
        _BSS_START = .;

        *(.bss)
        *(.bss*)

        _BSS_END = .;
    } > RAM  /* Contains values equal to zero only so no need to waste FLASH */
}

