
#include "memory_alloc.h"
#include <string.h>

malloc_record records[HEAP_MEMORY_RECORDS];
uint32_t heap[HEAP_MEMORY];

int8_t memory_alloc_init(uint32_t size)
{
    uint32_t aligned_size = WORD_ALIGN(size);
    uint32_t aligned_size_words = aligned_size / WORD_SIZE;
    malloc_record* record;
    int8_t record_index = -1;
    for (uint8_t i = 0; i < HEAP_MEMORY_RECORDS; i++)
    {
        if (records[i].state == MALLOC_IN_USE)
            continue;

        record_index = i;
        break;
    }

    if (record_index == -1)
        return -1;

    record = &records[record_index];
    record->start = &heap[0];
    record->end = record->start + aligned_size_words;
    record->size = size;

    for (uint8_t i = 0; i < HEAP_MEMORY_RECORDS; i++)
    {
		if ((uintptr_t)record->end > (uintptr_t)&heap[HEAP_MEMORY])
             return -1;

        int8_t block_collision = check_block_collision(record->start, record->end);

        if (block_collision == -1)
        {
            record->state = MALLOC_IN_USE;
            return record_index;
        }
        else
        {
            record->start = records[block_collision].end;
            record->end = record->start + aligned_size_words;
        }
    }

    return -1;
}

void* memory_alloc_get_ptr(int8_t handle)
{
    if (handle < 0 || handle >= HEAP_MEMORY_RECORDS || records[handle].state == MALLOC_NOT_IN_USE)
        return NULL;

    return (void*)records[handle].start;
}

uint8_t memory_alloc_free(int8_t handle)
{
    if (handle < 0 || handle >= HEAP_MEMORY_RECORDS || records[handle].state == MALLOC_NOT_IN_USE)
        return 0;

    records[handle].state = MALLOC_NOT_IN_USE;
    records[handle].size = 0;
    return 1;
}

uint8_t memory_alloc_consolidate()
{
    // First, sort ascending by start address
    memory_alloc_sort_ascending();

    uint32_t* next_free = &heap[0];
    for (uint8_t i = 0; i < HEAP_MEMORY_RECORDS; i++)
    {
        if (records[i].state == MALLOC_NOT_IN_USE)
            continue;

        malloc_record* record = &records[i];
        uint32_t aligned_size = WORD_ALIGN(record->size);
        uint32_t aligned_size_words = aligned_size / WORD_SIZE;

        if (record->start != next_free)
        {
            memmove(next_free, record->start, aligned_size);
            record->start = next_free;
            record->end = record->start + aligned_size_words;
        }

        next_free = record->end;
    }

    return 0;
}

void memory_alloc_sort_ascending()
{
	malloc_record tmp;
	for (uint8_t i = 0; i < HEAP_MEMORY_RECORDS; i++)
	{
		for (uint8_t j = 0; j < HEAP_MEMORY_RECORDS - i - 1; j++)
		{
			if (records[j].state == MALLOC_NOT_IN_USE || records[j + 1].state == MALLOC_NOT_IN_USE)
				continue;

			if ((uintptr_t)records[j + 1].start < (uintptr_t)records[j].start)
			{
				memcpy(&tmp, &records[j], sizeof(malloc_record));
				memcpy(&records[j], &records[j + 1], sizeof(malloc_record));
				memcpy(&records[j + 1], &tmp, sizeof(malloc_record));
			}
		}
	}
}

int8_t check_block_collision(uint32_t* start, uint32_t* end)
{
    for (uint8_t i = 0; i < HEAP_MEMORY_RECORDS; i++)
    {
        if (records[i].state == MALLOC_NOT_IN_USE)
            continue;

        if (start < records[i].end && end > records[i].start)
            return i;
    }

    return -1;
}