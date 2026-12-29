#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#include <string.h>
#define VEC(T) vec_##T
struct VEC(int) { int len; int cap; };
#define VEC_OK(v) ((v)->len >= 0 && (v)->len <= (v)->cap && (v)->cap <= INT_MAX / 4)
#define VEC_FN(T, f) vec_##T##_##f
static int VEC_FN(int, room)(int len, int cap)
    CERASTES_REQUIRES(len >= 0 && cap >= len)
    CERASTES_ENSURES(r, r == cap - len)
{
    assert(cap - len <= INT_MAX);
    return cap - len;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    assert(VEC_FN(int, room)(1, 2) < INT_MAX);
    return VEC_FN(int, room)(1, 2);
}
