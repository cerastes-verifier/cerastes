#include <cerastes.h>
#include <string.h>
#define SETTER(s, m) static void s##_set_##m(int v) { }
SETTER(pt, x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
