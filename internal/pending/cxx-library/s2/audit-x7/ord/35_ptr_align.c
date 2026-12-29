#include <cerastes.h>
#include <stdint.h>
#include <stddef.h>
#include <stdalign.h>
#define ALIGN_UP(x, a) (((x) + ((a) - 1)) & ~((size_t)(a) - 1))
#define IS_POW2(x) ((x) != 0 && (((x) & ((x) - 1)) == 0))
#define CACHELINE 64
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ALIGN_UP((size_t)5, 8) == 8 && IS_POW2(8);
}
