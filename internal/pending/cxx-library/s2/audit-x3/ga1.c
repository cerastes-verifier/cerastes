#include <cerastes.h>
#include <assert.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int x = 0; assert(x++ == 0); return x;
}
