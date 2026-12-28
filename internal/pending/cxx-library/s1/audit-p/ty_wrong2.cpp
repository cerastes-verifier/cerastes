#include <cstdlib>
#include <cerastes.h>
template<class F> constexpr int probe(F g)
{
    return noexcept(g(nullptr)) ? 1 : 2;
}
int f() CERASTES_ENSURES(r, r == 2)
{
    return probe(&std::free);
}
int main() { return f(); }
