#include <cerastes.h>
#include <ctype.h>
#include <limits.h>
int toupper(int c) CERASTES_REQUIRES(c >= 0 && c <= 127) CERASTES_ENSURES(r, r >= 0);
#define TABLE(X) X(up, toupper) 
#define DEF(n, fn) static int do_##n(int c) CERASTES_REQUIRES(c >= 0 && c <= 127) { return fn(c); }
TABLE(DEF)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
