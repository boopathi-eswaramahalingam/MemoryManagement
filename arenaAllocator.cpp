#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <cassert>
#include <new>
#include <type_traits>
#include <iostream>

struct Arena
{
    uint8_t *buf;
    size_t cap;
    size_t offset;

    explicit Arena(size_t capacity)
        : buf(static_cast<uint8_t *>(malloc(capacity))),
          cap(capacity),
          offset(0)
    {
        assert(buf && "Arena : malloc allocation failed");
    }

    Arena(void *memory, size_t capacity)
        : buf(static_cast<uint8_t *>(memory)),
          cap(capacity),
          offset(0) {}

    ~Arena() { free(buf); }

    Arena(const Arena &) = delete;
    Arena &operator=(const Arena &) = delete;

    void *alloc(size_t size, size_t alignment = 8)
    {
        size_t aligned = (offset + alignment - 1) & ~(alignment - 1);
        if (aligned + size > cap)
            return nullptr;
        offset = aligned + size;
        return buf + aligned;
    }

    template <typename T>
    T *alloc_array(size_t count)
    {
        void *ptr = alloc(sizeof(T) * count, alignof(T));
        if (!ptr)
            return nullptr;
        return static_cast<T *>(ptr);
    }

    size_t save() { return offset; }
    void restore(size_t saved_offset) { offset = saved_offset; }

    void reset() { offset = 0; }

    size_t used() const { return offset; }
    size_t remaining() const { return cap - offset; }
};

int main()
{
    Arena arena(1024);

    size_t mark = arena.save();

    int *scratch = arena.alloc_array<int>(100);
    // char *path = arena.alloc_array<char>(256);

    scratch[0] = 100;

    std::cout << scratch[0] << std::endl;
    std::cout << arena.remaining() << std::endl;

    arena.restore(mark);
}