#include "global.h"
#include "malloc.h"
#if TESTING
#include "test/test.h"
#endif

static void *sHeapStart;
static u32 sHeapSize;

ALIGNED(4) EWRAM_DATA u8 gHeap[HEAP_SIZE] = {0};

void PutMemBlockHeader(void *block, struct MemBlock *prev, struct MemBlock *next, u32 size)
{
    struct MemBlock *header = (struct MemBlock *)block;

    header->allocated = FALSE;
    header->locationHi = 0;
    header->magic = MALLOC_SYSTEM_ID;
    header->size = size;
    header->locationLo = 0;
    header->prev = prev;
    header->next = next;
}

void PutFirstMemBlockHeader(void *block, u32 size)
{
    PutMemBlockHeader(block, (struct MemBlock *)block, (struct MemBlock *)block, size - sizeof(struct MemBlock));
}

static void *AllocInternal(void *heapStart, u32 size, const char *location)
{
    struct MemBlock *pos = (struct MemBlock *)heapStart;
    struct MemBlock *head = pos;
    struct MemBlock *splitBlock;
    u32 foundBlockSize;

    // Alignment
    if (size & 3)
        size = 4 * ((size / 4) + 1);

    for (;;)
    {
        // Loop through the blocks looking for unused block that's big enough.

        if (!pos->allocated)
        {
            foundBlockSize = pos->size;

            if (foundBlockSize >= size)
            {
                if (foundBlockSize - size < 2 * sizeof(struct MemBlock))
                {
                    // The block isn't much bigger than the requested size,
                    // so just use it.
                    pos->allocated = TRUE;
                }
                else
                {
                    // The block is significantly bigger than the requested
                    // size, so split the rest into a separate block.
                    foundBlockSize -= sizeof(struct MemBlock);
                    foundBlockSize -= size;

                    splitBlock = (struct MemBlock *)(pos->data + size);

                    pos->allocated = TRUE;
                    pos->size = size;

                    PutMemBlockHeader(splitBlock, pos, pos->next, foundBlockSize);

                    pos->next = splitBlock;

                    if (splitBlock->next != head)
                        splitBlock->next->prev = splitBlock;
                }

                pos->locationHi = ((uintptr_t)location) >> 14;
                pos->locationLo = (uintptr_t)location;

                return pos->data;
            }
        }

        if (pos->next == head)
            return NULL;

        pos = pos->next;
    }
}

static void FreeInternal(void *heapStart, void *pointer)
{
    if (pointer)
    {
        struct MemBlock *head = (struct MemBlock *)heapStart;
        struct MemBlock *block = (struct MemBlock *)((u8 *)pointer - sizeof(struct MemBlock));
        AGB_ASSERT(block->magic == MALLOC_SYSTEM_ID);
        AGB_ASSERT(block->allocated == TRUE);
        block->allocated = FALSE;

        // If the freed block isn't the last one, merge with the next block
        // if it's not in use.
        if (block->next != head)
        {
            if (!block->next->allocated)
            {
                block->size += sizeof(struct MemBlock) + block->next->size;
                block->next->magic = 0;
                block->next = block->next->next;
                if (block->next != head)
                    block->next->prev = block;
            }
        }

        // If the freed block isn't the first one, merge with the previous block
        // if it's not in use.
        if (block != head)
        {
            if (!block->prev->allocated)
            {
                AGB_ASSERT(block->prev->magic == MALLOC_SYSTEM_ID);

                block->prev->next = block->next;

                if (block->next != head)
                    block->next->prev = block->prev;

                block->magic = 0;
                block->prev->size += sizeof(struct MemBlock) + block->size;
            }
        }
    }
}

static void *AllocZeroedInternal(void *heapStart, u32 size, const char *location)
{
    void *mem = AllocInternal(heapStart, size, location);

    if (mem != NULL)
    {
        if (size & 3)
            size = 4 * ((size / 4) + 1);

        CpuFill32(0, mem, size);
    }

    return mem;
}

void InitHeap(void *heapStart, u32 heapSize)
{
    sHeapStart = heapStart;
    sHeapSize = heapSize;
    PutFirstMemBlockHeader(heapStart, heapSize);
}

void PrintHeap(void)
{
    const struct MemBlock *head = HeapHead();
    const struct MemBlock *block = head;
    do
    {
        if (block->allocated)
        {
            const char *location = MemBlockLocation(block);
            if (location)
                DebugPrintf("%s: %d bytes allocated", location, block->size);
            else
                DebugPrintf("<unknown>: %d bytes allocated", block->size);
        }
        block = block->next;
    }
    while (block != head);
}

void *Alloc_(u32 size, const char *location)
{
    void *p = AllocInternal(sHeapStart, size, location);
    if (!p)
    {
        if (TESTING)
            PrintHeap();
        fatalf("%s: out of memory trying to allocate %d bytes", location, size);
    }
    return p;
}

void *AllocUnchecked_(u32 size, const char *location)
{
    return AllocInternal(sHeapStart, size, location);
}

void *AllocZeroed_(u32 size, const char *location)
{
    void *p = AllocZeroedInternal(sHeapStart, size, location);
    if (!p)
    {
        if (TESTING)
            PrintHeap();
        fatalf("%s: out of memory trying to allocate %d bytes", location, size);
    }
    return p;
}

void *AllocZeroedUnchecked_(u32 size, const char *location)
{
    return AllocZeroedInternal(sHeapStart, size, location);
}

void Free(void *pointer)
{
    FreeInternal(sHeapStart, pointer);
}

const struct MemBlock *HeapHead(void)
{
    return (const struct MemBlock *)sHeapStart;
}

const char *MemBlockLocation(const struct MemBlock *block)
{
    if (!block->allocated)
        return NULL;

    return (const char *)(ROM_START | (block->locationHi << 14) | block->locationLo);
}

// Neo Emerald diagnostic: verify the physical heap chain before following pointers.
void NeoUiHeapCheckpoint(const char *stage)
{
    const uintptr_t start = (uintptr_t)sHeapStart;
    const uintptr_t end = start + sHeapSize;
    uintptr_t cursor = start;
    const struct MemBlock *prev = (const struct MemBlock *)start;
    u32 freeBytes = 0, largest = 0, blocks = 0;

    fatal_assertf(start != 0 && sHeapSize >= sizeof(struct MemBlock), "UI HEAP NOT INITIALIZED %s", stage);
    for (;;)
    {
        fatal_assertf(cursor <= end - sizeof(struct MemBlock) && (cursor & 3) == 0, "UI HEAP RANGE %s", stage);
        const struct MemBlock *block = (const struct MemBlock *)cursor;
        fatal_assertf(block->magic == MALLOC_SYSTEM_ID && block->prev == prev, "UI HEAP HEADER %s BLOCK %d", stage, blocks);
        fatal_assertf(block->size <= end - cursor - sizeof(*block), "UI HEAP SIZE %s BLOCK %d", stage, blocks);
        uintptr_t next = cursor + sizeof(*block) + block->size;
        if (!block->allocated)
        {
            freeBytes += block->size;
            largest = max(largest, block->size);
        }
        blocks++;
        if (next == end)
        {
            fatal_assertf((uintptr_t)block->next == start, "UI HEAP END %s", stage);
            break;
        }
        fatal_assertf((uintptr_t)block->next == next, "UI HEAP LINK %s BLOCK %d", stage, blocks);
        prev = block;
        cursor = next;
    }
    DebugPrintf("NEO UI %s: free %d largest %d blocks %d", stage, freeBytes, largest, blocks);
}
