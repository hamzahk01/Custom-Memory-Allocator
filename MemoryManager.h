#pragma once
#include <cstddef>
#include <iostream>

struct BlockHeader {
    size_t size;           // Size of the block (excluding header)
    bool is_free;          // True if the block is available
    BlockHeader* next;     // Pointer to the next block in the list
    size_t allocation_id;  // Unique ID to help track allocations
};

class MemoryManager {
public:
    // Initializes the memory manager with a specific heap size
    MemoryManager(size_t heap_size);
    ~MemoryManager();

    // Allocate memory of given size
    void* Allocate(size_t size);

    // Free previously allocated memory
    void Free(void* ptr);

    // Print statistics about the heap (fragmentation, usage, etc.)
    void PrintStats() const;

    // Print unfreed allocations
    void PrintLeaks() const;

private:
    char* heap;              // The simulated heap memory
    size_t total_heap_size;
    BlockHeader* free_list;  // Head of the linked list of memory blocks
    size_t next_allocation_id;
    
    // Helper to merge adjacent free blocks
    void Coalesce();
};
