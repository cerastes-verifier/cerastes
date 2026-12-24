#include "proto.h"
#include <cstdio>
struct s { int a; int b; };
int f(int* p) REQUIRES(owns_(*p));
int f(int* p) { return p ? 1 : 0; }
int g(s* p) REQUIRES(owns_(p->a)) { return p ? 1 : 0; }
int h(int* p, int n) REQUIRES(owns_(p[n])) { return n + (p != nullptr); }
[[gnu::noinline]] int* null() { return nullptr; }
constexpr int c(int n) REQUIRES(n > 0) { return n; }
static_assert(c(3) == 3);
int main()
{
    int x = 1; s y{1, 2};
    if (f(&x) != 1 || g(&y) != 1 || h(&x, 0) != 1) return 1;
    std::puts("ok"); std::fflush(stdout);
#if K == 1
    return f(null());
#elif K == 2
    return g(static_cast<s*>(nullptr));
#elif K == 3
    return h(nullptr, 0);
#elif K == 4
    return f(nullptr);
#endif
}
