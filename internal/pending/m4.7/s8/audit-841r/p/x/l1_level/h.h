#include <cerastes.h>
#include <stddef.h>
enum { N = __INCLUDE_LEVEL__ };
int where(void)
    CERASTES_ENSURES(r, r == N);
