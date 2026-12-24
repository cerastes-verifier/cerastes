#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(int n, ...) { __builtin_va_list ap; __builtin_va_start(ap, n); int *r = (int*)__builtin_va_arg(ap, int (*)[++gx]); __builtin_va_end(ap); return r != 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
