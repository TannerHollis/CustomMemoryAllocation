/*
 * memory_alloc.h
 *
 *  Created on: Oct 28, 2023
 *      Author: Tanner
 */

#ifndef INC_MEMORY_ALLOC_H_
#define INC_MEMORY_ALLOC_H_

#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief The maximum number of memory allocation records. */
#define HEAP_MEMORY_RECORDS 10
/** @brief The total size of the heap in bytes. */
#define HEAP_MEMORY_BYTES 48000
/** @brief The size of a word in bytes, used for alignment. */
#define WORD_SIZE 4
/** @brief Macro to align a size to the nearest word boundary. */
#define WORD_ALIGN(x) (((x) + (WORD_SIZE-1)) & ~(WORD_SIZE-1))
/** @brief The total size of the heap in words. */
#define HEAP_MEMORY (HEAP_MEMORY_BYTES / WORD_SIZE)

/**
 * @brief Represents the state of a memory record.
 */
typedef enum malloc_record_state
{
	MALLOC_NOT_IN_USE = 0, /**< The record is not currently in use. */
	MALLOC_IN_USE = 1,     /**< The record is in use. */
} malloc_record_state;

/**
 * @brief Structure to track an allocated block of memory.
 */
typedef struct malloc_record
{
	malloc_record_state state; /**< The current state of the record. */
	uint32_t* start;           /**< The start address of the allocated block. */
	uint32_t* end;             /**< The end address of the allocated block. */
	uint32_t size;             /**< The original requested size in bytes. */
} malloc_record;

/**
 * @brief Allocates a block of memory from the heap.
 * @param size The number of bytes to allocate.
 * @return A handle to the allocated memory, or -1 if the allocation fails.
 */
int8_t memory_alloc_init(uint32_t size);

/**
 * @brief Retrieves a pointer to an allocated memory block from its handle.
 * @param handle The handle of the memory block.
 * @return A pointer to the memory block, or NULL if the handle is invalid.
 */
void* memory_alloc_get_ptr(int8_t handle);

/**
 * @brief Frees a previously allocated block of memory using its handle.
 * @param handle The handle of the memory block to free.
 * @return 1 on success, 0 on failure (e.g., if the handle is invalid).
 */
uint8_t memory_alloc_free(int8_t handle);

/**
 * @brief Defragments the heap by moving allocated blocks to the beginning.
 * @warning This function will invalidate pointers to any moved memory blocks.
 *          The user is responsible for updating their pointers after consolidation.
 * @return 0 on success.
 */
uint8_t memory_alloc_consolidate();

/**
 * @brief Sorts the memory records in ascending order based on their start address.
 *        This is a helper function for `memory_alloc_consolidate`.
 */
void memory_alloc_sort_ascending();

/**
 * @brief Checks if a new memory block would overlap with any existing blocks.
 * @param start The start address of the new block.
 * @param end The end address of the new block.
 * @return The index of the colliding block, or -1 if there is no collision.
 */
int8_t check_block_collision(uint32_t* start, uint32_t* end);

#ifdef __cplusplus
}
#endif

#endif /* INC_MEMORY_ALLOC_H_ */
