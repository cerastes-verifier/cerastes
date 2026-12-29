#include <cerastes.h>
#define FN(T, n) T##_##n
int FN(vec, size)(void) { return 1; }
enum { k8, i386, sse, amd64, x86, mmx, pic, seg, gs, fs, abm, bmi, avx, fma, adx, sha, popcnt, code, model, small };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
