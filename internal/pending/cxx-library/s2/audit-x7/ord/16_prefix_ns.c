#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#define NS(name) mylib_##name
#define NS2(name) __mylib_##name
#define PRIV(name) _##name
static int PRIV(size)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
static int NS(init)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return NS(init)();
}
