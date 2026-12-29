#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define E()
#define E2()
#define DEFER(x) x E2()
#define EVAL(x) x
#define ID(x) x
#define P(a, ...) a C2(__VA_ARGS__)
#define Q(a, b, c) b##c
#define X_32767 1
#define X_0x7fff 2
#define NONE
#define A2 NONE, X_
#define L(q, z) EVAL(q(A2, SHRT_MAX))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return L(Q DEFER(E)(), 0);
}
