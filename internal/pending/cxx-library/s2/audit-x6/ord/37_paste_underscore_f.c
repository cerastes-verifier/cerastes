#include <cerastes.h>
#include <stdint.h>
#define PRIV(f) _##f
#define FN(p, f) p##_##f
static int FN(list, size)(void) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
