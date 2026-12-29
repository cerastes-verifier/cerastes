#include <cerastes.h>
#include <math.h>
#include <float.h>
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define FEQ(a, b) (ABS((a) - (b)) <= DBL_EPSILON)
#define FN(T, n) T##_##n
static float FN(vec, f)(float x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return FEQ(1.0, 1.0);
}
