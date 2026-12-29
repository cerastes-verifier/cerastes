#include <cerastes.h>
#include <assert.h>
#ifdef assert
#undef assert
#endif
#define assert(c) ((void)0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
