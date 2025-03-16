#include "leak_detector.hpp"
#include <cstddef>
#include <new>

namespace {
constexpr size_t POOL_SIZE = 65536;
alignas(std::max_align_t) char pool[POOL_SIZE];

cls07::Meta *free_list = nullptr;

void initialize_pool() {
    free_list = reinterpret_cast<cls07::Meta *>(pool);
    free_list->next = nullptr;
    free_list->size = POOL_SIZE;
    free_list->isFree = true;
}
} // namespace

void *operator new(size_t size) {
    if (free_list == nullptr) {
        initialize_pool();
    }

    cls07::Meta **current = &free_list;
    while (*current != nullptr) {
        if ((*current)->isFree &&
            (*current)->size >= size + sizeof(cls07::Meta)) {
            cls07::Meta *allocated_block = *current;
            size_t remaining_size =
                allocated_block->size - size - sizeof(cls07::Meta);

            if (remaining_size > sizeof(cls07::Meta)) {
                cls07::Meta *new_free_block = reinterpret_cast<cls07::Meta *>(
                    reinterpret_cast<char *>(allocated_block) +
                    sizeof(cls07::Meta) + size);
                new_free_block->size = remaining_size;
                new_free_block->isFree = true;
                new_free_block->next = allocated_block->next;

                *current = new_free_block;
            } else {
                *current = allocated_block->next;
            }

            allocated_block->size = size + sizeof(cls07::Meta);
            allocated_block->isFree = false;
            allocated_block->next = nullptr;

            return reinterpret_cast<char *>(allocated_block) +
                   sizeof(cls07::Meta);
        }
        current = &((*current)->next);
    }

    throw std::bad_alloc();
}

void operator delete(void *addr) noexcept {
    if (addr == nullptr) {
        return;
    }

    cls07::Meta *block_to_free = reinterpret_cast<cls07::Meta *>(
        reinterpret_cast<char *>(addr) - sizeof(cls07::Meta));

    block_to_free->isFree = true;

    block_to_free->next = free_list;
    free_list = block_to_free;
}

namespace cls07 {
LeakDetector::LeakDetector() : current_block(pool) {}

void *LeakDetector::GetNextLeakedAddress() {
    while (current_block < pool + POOL_SIZE) {
        Meta *meta = reinterpret_cast<Meta *>(current_block);
        void *user_addr = current_block + sizeof(Meta);
        current_block += meta->size;

        if (!meta->isFree) {
            return user_addr;
        }
    }
    return nullptr;
}
} // namespace cls07