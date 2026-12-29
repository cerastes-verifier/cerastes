#include <cerastes.h>
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#ifdef NDEBUG
#define VERIFY(c) ((void)(c))
#else
#define VERIFY(c) assert(c)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    VERIFY(CHAR_BIT == 8);
    assert(INT_MAX > 1);
    return 1;
}
