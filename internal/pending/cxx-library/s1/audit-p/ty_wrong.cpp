#include <cstdlib>
#include <cerastes.h>
template<class T> struct ne { enum { v = 2 }; };
template<class R, class... P> struct ne<R (*)(P...) noexcept> { enum { v = 1 }; };
int f() CERASTES_ENSURES(r, r == 2)
{
    return ne<decltype(&std::free)>::v;
}
int main() { return f(); }
