#include <cerastes.h>
#include <stddef.h>
/* three objects of 8 bytes from a bump allocator that keeps every object aligned for max_align_t */
int main(void)
{
    unsigned char pool[24] = {0};
    size_t align = alignof(max_align_t);
    size_t used = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && align == 8 && used == (size_t)i * 8)
    CERASTES_DECREASES(3 - i)
    while (i < 3)
    {
        pool[used] = (unsigned char)1;
        used = used + (((size_t)8 + align - 1) / align) * align;
        i = i + 1;
    }
    return pool[0] == 1 ? 0 : 1;
}
