#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
namespace n { int *get(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)); }
void ug(void)
    CERASTES_ENSURES(1 == 1)
{
    *n::get() = 1;
}
namespace { int *w1(void) CERASTES_ENSURES(1 == 1) { static int a; return &a; } }
int *w2(void) CERASTES_ENSURES(1 == 1) { return w1(); }
