#include <cerastes.h>
#include <stdatomic.h>
#define C2(a, b) a##b
#define E()
#define E2()
#define DEFER(x) x E2()
#define OBSTRUCT(x) x DEFER(E2)()
#define ID(x) x
#define DROP(x)
#define DROP2(x, y)
#define X___c11_atomic_thread_fence(n) 1
#define X___atomic_thread_fence(n) 2
#define L(q, e, w, x) q(X_, x) w(atomic_thread_fence e (0))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return L(C2, +, DROP, ID(L(DROP2, OBSTRUCT(E)(), ID, )));
}
