#include <stdint.h>
uint64_t value_barrier_64(uint64_t a)
{
    uint64_t r;
    __asm__("" : "=r"(r) : "0"(a));
    return r;
}
