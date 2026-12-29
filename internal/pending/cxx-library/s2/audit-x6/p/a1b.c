#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define E()
#define E2()
#define DEFER(x) x E2()
#define EVAL(x) x
#define ID(x) x
#define P(a, b, c) X_##c
#define X_32767 1
#define X_0x7fff 2
#define A2 1, 2
#define L(q) EVAL(q(A2, SHRT_MAX))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return L(P DEFER(E)());
}
