#include "hal_flash_bank_impl.h"
#include <board_emmc.h>
#include <../../utils/utils/utils.h>

#define HAL_FLASH_BANK_IMPL_BANKS_NUM 2
#define HAL_FLASH_BANK_IMPL_BLOCKS_TOTAL 8
#define HAL_FLASH_BANK_IMPL_BLOCK_SIZE FSL_SDMMC_DEFAULT_BLOCK_SIZE

#define HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK (HAL_FLASH_BANK_IMPL_BLOCKS_TOTAL / HAL_FLASH_BANK_IMPL_BANKS_NUM)
#define HAL_FLASH_BANK_IMPL_BYTES_PER_BANK (HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK * HAL_FLASH_BANK_IMPL_BLOCK_SIZE)

/* Locate the storage at the very end of the flash */
#define HAL_FLASH_BANK_EMMC_TOTAL_BLOCKS_COUNT 30621696
#define HAL_FLASH_BANK_IMPL_START_BLOCK (HAL_FLASH_BANK_EMMC_TOTAL_BLOCKS_COUNT - HAL_FLASH_BANK_IMPL_BLOCKS_TOTAL)

static uint32_t hal_flash_bank_impl_get_size(void *context)
{
    return HAL_FLASH_BANK_IMPL_BYTES_PER_BANK;
}

static uint32_t hal_flash_bank_impl_get_alignment(void *context)
{
    return 1;
}

static void hal_flash_bank_impl_erase(void *context, int bank)
{
    uint8_t *block = malloc(HAL_FLASH_BANK_IMPL_BLOCK_SIZE);
    assert(block != NULL);
    memset(block, 0xFF, HAL_FLASH_BANK_IMPL_BLOCK_SIZE);

    /* Emulate erase by setting an entire bank to 0xFF */
    const uint32_t bank_start_block = HAL_FLASH_BANK_IMPL_START_BLOCK + (bank * HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK);
    for (size_t b = 0; b < HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK; ++b) {
        const status_t status = MMC_WriteBlocks(board_emmc_get_handle(), block, bank_start_block + b, 1);
        assert(status == kStatus_Success);
    }

    /* Release block buffer */
    free(block);
}

static void hal_flash_bank_impl_read(void *context, int bank, uint32_t offset, uint8_t *buffer, uint32_t size)
{
    const uint32_t bank_start_block = HAL_FLASH_BANK_IMPL_START_BLOCK + (bank * HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK);
    const uint32_t block_offset = offset / HAL_FLASH_BANK_IMPL_BLOCK_SIZE;
    const uint32_t byte_offset = offset % HAL_FLASH_BANK_IMPL_BLOCK_SIZE;
    const uint32_t block_count = UTILS_CEIL_DIV(size + byte_offset, HAL_FLASH_BANK_IMPL_BLOCK_SIZE);

    /* Allocate temporary buffer for full blocks */
    uint8_t *temp_buffer = malloc(HAL_FLASH_BANK_IMPL_BLOCK_SIZE * block_count);
    assert(temp_buffer != NULL);

    /* Read the required number of full blocks */
    const status_t status = MMC_ReadBlocks(board_emmc_get_handle(), temp_buffer, bank_start_block + block_offset, block_count);
    assert(status == kStatus_Success);

    /* Copy the requested data */
    memcpy(buffer, &temp_buffer[byte_offset], size);

    /* Release temporary buffer */
    free(temp_buffer);
}

void hal_flash_bank_impl_write(void *context, int bank, uint32_t offset, const uint8_t *data, uint32_t size)
{
    const uint32_t bank_start_block = HAL_FLASH_BANK_IMPL_START_BLOCK + (bank * HAL_FLASH_BANK_IMPL_BLOCKS_PER_BANK);
    const uint32_t block_offset = offset / HAL_FLASH_BANK_IMPL_BLOCK_SIZE;
    const uint32_t byte_offset = offset % HAL_FLASH_BANK_IMPL_BLOCK_SIZE;
    const uint32_t block_count = UTILS_CEIL_DIV(size + byte_offset, HAL_FLASH_BANK_IMPL_BLOCK_SIZE);

    /* Allocate temporary buffer for full blocks */
    uint8_t *temp_buffer = malloc(HAL_FLASH_BANK_IMPL_BLOCK_SIZE * block_count);
    assert(temp_buffer != NULL);

    /* Read blocks into temp buffer */
    status_t status = MMC_ReadBlocks(board_emmc_get_handle(), temp_buffer, bank_start_block + block_offset, block_count);
    assert(status == kStatus_Success);

    /* Update portion of the buffer with new data */
    memcpy(&temp_buffer[byte_offset], data, size);

    /* Write back to eMMC */
    status = MMC_WriteBlocks(board_emmc_get_handle(), temp_buffer, bank_start_block + block_offset, block_count);
    assert(status == kStatus_Success);

    /* Release temporary buffer */
    free(temp_buffer);
}

static const hal_flash_bank_t hal_flash_bank =
{
    .get_size = hal_flash_bank_impl_get_size,
    .get_alignment = hal_flash_bank_impl_get_alignment,
    .erase = hal_flash_bank_impl_erase,
    .read = hal_flash_bank_impl_read,
    .write = hal_flash_bank_impl_write
};

const hal_flash_bank_t *hal_flash_bank_impl_get_instance(void)
{
    return &hal_flash_bank;
}
