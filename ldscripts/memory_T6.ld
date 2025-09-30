/*
 * GENERATED FILE - DO NOT EDIT
 * (c) Code Red Technologies Ltd, 2008-2013
 * (c) NXP Semiconductors 2013-2018
 * Generated linker script file for MIMXRT1052xxxxB
 * Created from memory.ldt by FMCreateLinkMemory
 * Using Freemarker v2.3.23
 * MCUXpresso IDE v10.2.1 [Build 795] [2018-07-25] on 2018-08-27 07:03:24
 */

MEMORY
{
  /* Define each memory region */
  SRAM_OC (rwx) : ORIGIN = 0x20200000, LENGTH = 0x10000 /* 64K bytes (alias RAM) */
  SRAM_DTC (rwx) : ORIGIN = 0x20000000, LENGTH = 0x70000 /* 448K bytes (alias RAM3) */

  BOARD_SDRAM_OS_CODE (rwx) : ORIGIN = 0x80000000, LENGTH = 0x400000 /* 4M bytes (alias RAM4) */
  BOARD_SDRAM (rwx) : ORIGIN = 0x80400000, LENGTH = 0xA00000 /* 10M bytes (alias RAM4) */
  BOARD_SDRAM_NOCACHE (rwx) : ORIGIN = 0x80E00000, LENGTH = 0x200000 /* 2M bytes*/
}

__base_BOARD_SDRAM_OS_CODE = 0x80000000; /* BOARD_SDRAM_OS_CODE */
