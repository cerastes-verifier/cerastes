#include <cerastes.h>
#include <limits.h>
#define VEC_FN(T, f) vec_##T##_##f
static int VEC_FN(int, room)(int len) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
