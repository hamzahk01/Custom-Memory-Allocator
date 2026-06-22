#include "MemoryManager.h"
#include <iostream>
#include <iomanip>

MemoryManager::MemoryManager(size_t heap_size) {
    total_heap_size = heap_size;
    heap = new char[total_heap_size];
    
    // Initialize the first block to span the entire heap
    free_list = reinterpret_cast<BlockHeader*>(heap);
    free_list->size = total_heap_size - sizeof(BlockHeader);
    free_list->is_free = true;
    free_list->next = nullptr;
    free_list->allocation_id = 0;
    
    next_allocation_id = 1;
    std::cout << "MemoryManager initialized with " << total_heap_size << " bytes.\n";
}

MemoryManager::~MemoryManager() {
    PrintLeaks();
    delete[] heap;
    std::cout << "MemoryManager shut down.\n";
}

void* MemoryManager::Allocate(size_t size) {
    if (size == 0) return nullptr;

    // Align size to 8 bytes for better performance and to meet alignment requirements of most types
    size_t aligned_size = (size + 7) & ~7;

    BlockHeader* current = free_list;
    while (current != nullptr) {
        if (current->is_free && current->size >= aligned_size) {
            // Found a block. Can we split it?
            // Only split if the remaining space is large enough to hold a BlockHeader + at least 8 bytes
            if (current->size >= aligned_size + sizeof(BlockHeader) + 8) {
                // Calculate the location of the new block
                char* current_ptr = reinterpret_cast<char*>(current);
                BlockHeader* next_block = reinterpret_cast<BlockHeader*>(current_ptr + sizeof(BlockHeader) + aligned_size);
                
                // Initialize the new block
                next_block->size = current->size - aligned_size - sizeof(BlockHeader);
                next_block->is_free = true;
                next_block->next = current->next;
                next_block->allocation_id = 0;
                
                // Update current block
                current->size = aligned_size;
                current->next = next_block;
            }
            
            current->is_free = false;
            current->allocation_id = next_allocation_id++;
            std::cout << "Allocated " << size << " bytes (aligned to " << aligned_size << ") as allocation #" << current->allocation_id << ".\n";
            
            // Return pointer to the data section (right after the header)
            return reinterpret_cast<void*>(reinterpret_cast<char*>(current) + sizeof(BlockHeader));
        }
        current = current->next;
    }
    
    std::cerr << "Out of memory! Failed to allocate " << size << " bytes.\n";
    return nullptr;
}

void MemoryManager::Free(void* ptr) {
    if (!ptr) return;

    // Recover the block header
    char* char_ptr = static_cast<char*>(ptr);
    BlockHeader* block = reinterpret_cast<BlockHeader*>(char_ptr - sizeof(BlockHeader));
    
    if (block->is_free) {
        std::cerr << "Double free detected on pointer " << ptr << "\n";
        return;
    }
    
    block->is_free = true;
    std::cout << "Freed allocation #" << block->allocation_id << " (" << block->size << " bytes).\n";
    
    Coalesce();
}

void MemoryManager::Coalesce() {
    BlockHeader* current = free_list;
    while (current != nullptr && current->next != nullptr) {
        if (current->is_free && current->next->is_free) {
            // Merge the next block into the current block
            current->size += sizeof(BlockHeader) + current->next->size;
            current->next = current->next->next;
            // Do not advance current, as the new merged block might be mergeable with the *next* next block
        } else {
            current = current->next;
        }
    }
}

void MemoryManager::PrintStats() const {
    size_t free_memory = 0;
    size_t allocated_memory = 0;
    size_t free_blocks = 0;
    size_t allocated_blocks = 0;
    size_t overhead = 0;

    BlockHeader* current = free_list;
    std::cout << "\n--- Memory Heap Layout ---\n";
    while (current != nullptr) {
        std::cout << "Block at " << current << " | Size: " << std::setw(6) << current->size 
                  << " | Free: " << (current->is_free ? "Yes" : "No ");
        if (!current->is_free) {
            std::cout << " | Alloc ID: " << current->allocation_id;
        }
        std::cout << "\n";

        overhead += sizeof(BlockHeader);
        if (current->is_free) {
            free_memory += current->size;
            free_blocks++;
        } else {
            allocated_memory += current->size;
            allocated_blocks++;
        }
        current = current->next;
    }
    std::cout << "--------------------------\n";
    std::cout << "Total Heap Size:   " << total_heap_size << " bytes\n";
    std::cout << "Allocated Memory:  " << allocated_memory << " bytes in " << allocated_blocks << " blocks\n";
    std::cout << "Free Memory:       " << free_memory << " bytes in " << free_blocks << " blocks\n";
    std::cout << "Header Overhead:   " << overhead << " bytes\n";
    std::cout << "--------------------------\n\n";
}

void MemoryManager::PrintLeaks() const {
    std::cout << "\n--- Leak Detection Report ---\n";
    size_t leaks_found = 0;
    size_t leaked_bytes = 0;
    BlockHeader* current = free_list;
    while (current != nullptr) {
        if (!current->is_free) {
            std::cout << "LEAK DETECTED: Allocation #" << current->allocation_id 
                      << " of size " << current->size << " bytes not freed.\n";
            leaks_found++;
            leaked_bytes += current->size;
        }
        current = current->next;
    }
    
    if (leaks_found == 0) {
        std::cout << "No memory leaks detected. Great job!\n";
    } else {
        std::cout << "Total Leaks: " << leaks_found << " blocks, " << leaked_bytes << " bytes.\n";
    }
    std::cout << "-----------------------------\n\n";
}
