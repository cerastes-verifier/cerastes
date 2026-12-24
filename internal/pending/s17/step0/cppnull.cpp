// the C++ spelling takes a reference: can a null place still be seen?
#include <cstdio>
#include "proto.h"
namespace cerastes {
template <class T>
[[gnu::access(none, 1)]] inline bool owns(const T& place) noexcept
{
    const void* p = __builtin_addressof(place);
    __asm__("" : "+r"(p));
    return p != nullptr;
}
}
int f(int* p) REQUIRES(cerastes::owns(*p));
int f(int* p) { return p ? 1 : 0; }
int g(int* p, int n) REQUIRES(n == 0 || cerastes::owns(*p)) { return n + (p != nullptr); }
[[gnu::noinline]] int* null() { return nullptr; }
int main()
{
    int x;
    contract_assert(cerastes::owns(x));
    x = 1;
    if (f(&x) != 1 || g(null(), 0) != 0) return 1;
    std::puts("ok"); std::fflush(stdout);
#if K == 1
    return f(null());
#elif K == 2
    return f(nullptr);
#elif K == 3
    return g(null(), 1);
#endif
}
