#include "todos/allocator_interface.hpp"
#include "todos/system.hpp"

#include "lib/stb_sprintf.h"

// Disclaimer: AI written.
// TODO: Rewrite by hand!

namespace todos {
    static constexpr size_t ALIGN = 8;

    inline size_t align_up(size_t n) {
        return (n + (ALIGN - 1)) & ~(ALIGN - 1);
    }

    struct block {
        size_t size;
        bool free;
        block* next;
    };

    static uint8_t* heap_start = nullptr;
    static size_t heap_size = 0;
    static block* free_list = nullptr;

    void heap_init(void* mem, size_t size) {
        heap_start = static_cast<uint8_t*>(mem);
        heap_size = align_up(size);

        free_list = reinterpret_cast<block*>(heap_start);

        free_list->size = heap_size - sizeof(block);
        free_list->free = true;
        free_list->next = nullptr;
    }

    void* kmalloc(size_t sz) {
        if (sz == 0) return nullptr;

        sz = align_up(sz);

        block* curr = free_list;

        while (curr) {
            if (curr->free && curr->size >= sz) {

                // split if enough space remains for another block
                if (curr->size >= sz + sizeof(block) + ALIGN) {
                    auto* new_block =
                        reinterpret_cast<block*>(
                            reinterpret_cast<uint8_t*>(curr) + sizeof(block) + sz
                        );

                    new_block->size = curr->size - sz - sizeof(block);
                    new_block->free = true;
                    new_block->next = curr->next;

                    curr->next = new_block;
                    curr->size = sz;
                }

                curr->free = false;
                return reinterpret_cast<uint8_t*>(curr) + sizeof(block);
            }

            curr = curr->next;
        }

        return nullptr; // out of memory
    }

    void kfree(void* mem) {
        if (!mem) return;

        block* blk = reinterpret_cast<block*>(
            static_cast<uint8_t*>(mem) - sizeof(block)
        );

        blk->free = true;

        // forward coalescing
        if (blk->next && blk->next->free) {
            blk->size += sizeof(block) + blk->next->size;
            blk->next = blk->next->next;
        }

        // full pass coalescing (simple but O(n))
        block* curr = free_list;
        while (curr && curr->next) {
            if (curr->free && curr->next->free) {
                curr->size += sizeof(block) + curr->next->size;
                curr->next = curr->next->next;
            } else {
                curr = curr->next;
            }
        }
    }
}
