#include <cerastes.h>
#include <limits>
#include <cstdint>
#define ENUM_FLAG_OPS(E)     constexpr E operator|(E a, E b) { return static_cast<E>(static_cast<unsigned>(a) | static_cast<unsigned>(b)); }
enum class perm : unsigned { r = 1, w = 2 };
ENUM_FLAG_OPS(perm)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return (perm::r | perm::w) == static_cast<perm>(3) ? 1 : 0;
}
