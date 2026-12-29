#include <cerastes.h>
#include <stdlib.h>
#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define XMALLOC_ARRAY(T, n) ((T*)xmalloc((n) * sizeof(T)))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int x = 3;
    if (unlikely(x != 3)) { return 0; }
    return 1;
}
