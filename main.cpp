#include <iostream>
#include <string>
#include <unordered_map>
#include "MemoryManager.h"

void PrintHelp() {
    std::cout << "Available commands:\n"
              << "  alloc <name> <size> - Allocate memory and assign it a name\n"
              << "  free <name>         - Free previously allocated memory by name\n"
              << "  stats               - Show heap statistics and layout\n"
              << "  help                - Show this help message\n"
              << "  exit                - Exit the program and show leak report\n";
}

int main() {
    std::cout << "=== Custom Memory Allocator CLI ===\n";
    // Initialize 1MB heap
    MemoryManager mm(1024 * 1024);
    
    std::unordered_map<std::string, void*> allocations;
    std::string command;
    
    PrintHelp();
    
    while (true) {
        std::cout << "> ";
        if (!(std::cin >> command)) {
            break; // Handle EOF or input failure
        }
        
        if (command == "exit") {
            break;
        } else if (command == "help") {
            PrintHelp();
        } else if (command == "stats") {
            mm.PrintStats();
        } else if (command == "alloc") {
            std::string name;
            size_t size;
            if (!(std::cin >> name >> size)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input for alloc. Expected: alloc <name> <size>\n";
                continue;
            }
            
            if (allocations.find(name) != allocations.end()) {
                std::cout << "Name '" << name << "' is already in use. Please choose another name.\n";
                continue;
            }
            
            void* ptr = mm.Allocate(size);
            if (ptr != nullptr) {
                allocations[name] = ptr;
                std::cout << "Success: Assigned pointer " << ptr << " to '" << name << "'.\n";
            }
        } else if (command == "free") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input for free. Expected: free <name>\n";
                continue;
            }
            
            auto it = allocations.find(name);
            if (it != allocations.end()) {
                mm.Free(it->second);
                allocations.erase(it);
                std::cout << "Success: Memory associated with '" << name << "' has been freed.\n";
            } else {
                std::cout << "Error: No allocation found with name '" << name << "'.\n";
            }
        } else {
            std::cout << "Unknown command: " << command << "\n";
            // Clear rest of line to avoid issues with bad input
            std::cin.ignore(10000, '\n');
        }
    }
    
    // The destructor of MemoryManager will automatically print leaks
    return 0;
}
