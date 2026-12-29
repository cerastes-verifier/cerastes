#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define E()
#define E2()
#define DEFER(x) x E2()
#define EVAL(x) x
#define ID(x) x
#include <stdatomic.h>
#define X___c11_atomic_thread_fence(n) 1,
#define X___atomic_thread_fence(n) 2,
#define X_z
#define FIRST(a, ...) a
#define T(x) FIRST(x)
#define L(x) C2(X_, x) atomic_thread_fence E() (0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return T(L(ID(L(z))));
}
