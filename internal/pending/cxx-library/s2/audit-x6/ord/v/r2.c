#include <cerastes.h>
#include <stdint.h>
#define VEC(T) vec_##T
#define VEC_FN(T, name) vec_##T##_##name
typedef struct { int len; int cap; } VEC(int);
static int VEC_FN(int, len)(int n) { return n; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
