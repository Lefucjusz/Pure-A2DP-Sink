ENTRY(ResetISR)

__sdram_non_cached_start = ORIGIN(BOARD_SDRAM_NOCACHE);
__sdram_non_cached_end = ORIGIN(BOARD_SDRAM_NOCACHE) + LENGTH(BOARD_SDRAM_NOCACHE);

__sdram_cached_start = ORIGIN(BOARD_SDRAM);
__sdram_cached_end = ORIGIN(BOARD_SDRAM) + LENGTH(BOARD_SDRAM);

__oc_ram_start = ORIGIN(SRAM_OC);
__oc_ram_end = ORIGIN(SRAM_OC) + LENGTH(SRAM_OC);

__dtcm_ram_start = ORIGIN(SRAM_DTC);
__dtcm_ram_end = ORIGIN(SRAM_DTC) + LENGTH(SRAM_DTC);

SECTIONS
{
    /* Image Vector Table and Boot Data for booting from external flash */
    .boot_hdr : ALIGN(4)
    {
        FILL(0x00)
        __boot_hdr_start__ = ABSOLUTE(.);
        KEEP(*(.boot_hdr.conf))
        . = 0x400;
        KEEP(*(.boot_hdr.ivt))
        . = 0x420;
        KEEP(*(.boot_hdr.boot_data))
        . = 0x430;
        KEEP(*(.boot_hdr.dcd_data))
        __boot_hdr_end__ = ABSOLUTE(.);
        . = 0x1000;
    } > BOARD_SDRAM_OS_CODE

    /* Data sections descriptors for startup initialization */
    .text : ALIGN(4)
    {
        FILL(0x00)
        __vectors_start__ = ABSOLUTE(.);
        KEEP(*(.isr_vector))
        /* Global Section Table */
        . = ALIGN(4);
        __section_table_start = .;
        __data_section_table = .;
        LONG(LOADADDR(.data));
        LONG(    ADDR(.data));
        LONG(  SIZEOF(.data));
        __data_section_table_end = .;
        __bss_section_table = .;
        LONG(    ADDR(.bss));
        LONG(  SIZEOF(.bss));
        __bss_section_table_end = .;
        __section_table_end = . ;
        /* End of Global Section Table */
    } > BOARD_SDRAM_OS_CODE

    /* Init code */
    .text : ALIGN(4)
    {
        *(.after_vectors*)
    } > BOARD_SDRAM_OS_CODE

    /* MAIN TEXT SECTION */
    .text : ALIGN(4)
    {
       *(.text*)
       *(.rodata .rodata.* .constdata .constdata.*)
       . = ALIGN(4);
    } > BOARD_SDRAM_OS_CODE

    /* For exception handling/unwind - some Newlib functions (in common
     * with C++ and STDC++) use this. */
    .ARM.extab : ALIGN(4)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > BOARD_SDRAM_OS_CODE

    __exidx_start = .;
    .ARM.exidx : ALIGN(4)
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > BOARD_SDRAM_OS_CODE
    __exidx_end = .;

    _etext = .;

    /* MAIN DATA SECTION */
    .uninit_RESERVED : ALIGN(4)
    {
        KEEP(*(.bss.$RESERVED*))
        . = ALIGN(4) ;
        _end_uninit_RESERVED = .;
    } > BOARD_SDRAM_OS_CODE

    /* Main DATA section (SRAM_DTC) */
    .data : ALIGN(4)
    {
       FILL(0xff)
       _data = . ;
       *(NonCacheable.init)
       *(vtable)
       *(.data*)
       *(.ramfunc*)
       . = ALIGN(4) ;
       _edata = . ;
    } > SRAM_DTC AT > BOARD_SDRAM_OS_CODE

    /* MAIN BSS SECTION */
    .bss (NOLOAD) : ALIGN(4)
    {
        _bss = .;
        *(NonCacheable)
        *(COMMON)
        *(.bss*)
        . = ALIGN(4);
        _ebss = .;
        PROVIDE(end = .);
    } > SRAM_DTC

    /* NOINIT section for BOARD_SDRAM */
    .noinit_SDRAM (NOLOAD) : ALIGN(4)
    {
       *(.sdram)
       *(.noinit.$RAM4*)
       *(.noinit.$BOARD_SDRAM*)
       . = ALIGN(4) ;
    } > BOARD_SDRAM

    /* DEFAULT NOINIT SECTION */
    .noinit (NOLOAD): ALIGN(4)
    {
        _noinit = .;
        *(.noinit*)
         . = ALIGN(4) ;
        _end_noinit = .;
    } > BOARD_SDRAM_OS_CODE

    /* Non-cacheable region in external SDRAM */
    .sdramnoncacheable (NOLOAD) : ALIGN(4)
    {
		*(.sdramnoncacheable)
		*(.sdramnoncacheable.*)
    } > BOARD_SDRAM_NOCACHE

    /* Reserve and place heap within memory map */
    _heap_size = 0x20000; /* 128KiB */
    .heap : ALIGN(4)
    {
        _heap_start = .;
        . += _heap_size;
        . = ALIGN(4);
        _heap_limit = .;
    } > BOARD_SDRAM

    /* Reserve space in memory for stack */
    _stack_size = 0x4000; /* 16KiB */
    .stack_reserve :
    {
        . += _stack_size;
    } > SRAM_DTC

    /* Locate actual stack in memory map */
    .stack __dtcm_ram_end - _stack_size :  ALIGN(4)
    {
        _stack_base = .;
        . = ALIGN(4);
        _stack_top = . + _stack_size;
    } > SRAM_DTC

    /* Provide basic symbols giving location and size of main text
     * block, including initial values of RW data sections. Note that
     * these will need extending to give a complete picture with
     * complex images (e.g multiple Flash banks). */
    _image_start = LOADADDR(.text);
    _image_end = LOADADDR(.data) + SIZEOF(.data);
    _image_size = _image_end - _image_start;
}
