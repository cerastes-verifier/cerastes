#include <cerastes.h>
#include <cstddef>
#define DEFINE_PAIR(T, name) \
    struct name { T first; T second; }; \
    static T name##_##sum(T a, T b) CERASTES_REQUIRES(a >= 0 && a < 100 && b >= 0 && b < 100) CERASTES_ENSURES(r, r == a + b) { return a + b; }
DEFINE_PAIR(int, ipair)
std::size_t count(std::size_t n)
    CERASTES_ENSURES(r, r == n)
{
    return n;
}
int main()
    CERASTES_ENSURES(r, r == 3)
{
    return ipair_sum(1, 2);
}
