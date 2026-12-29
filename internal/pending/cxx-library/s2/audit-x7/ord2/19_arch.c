#include <cerastes.h>
#include <stdint.h>
#include <limits.h>
#if UINTPTR_MAX == UINT64_MAX
#define BITS 64
#else
#define BITS 32
#endif
#if INT_MAX == 2147483647 && LONG_MAX > INT_MAX
#define LP64 1
#endif
#if CHAR_MIN < 0
#define SIGNED_CHAR 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return BITS == 64 && LP64;
}
