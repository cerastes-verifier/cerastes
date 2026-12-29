#include <cerastes.h>
#include <assert.h>
#include <ctype.h>
int tolower(int c) CERASTES_REQUIRES(c >= 0 && c <= 127) CERASTES_ENSURES(r, r >= 0);
static int f(void) { assert(tolower('A') >= 0); return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
