#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 2)
{
    return noexcept((&std::free)(nullptr)) ? 1 : 2;
}
int main() { return f(); }
