#include <cerastes.h>
#include <atomic>
#include <string>
#include <type_traits>
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long k) CERASTES_ENSURES(r, r == 2) { return 2; }
int g(unsigned k) CERASTES_ENSURES(r, r == 3) { return 3; }
constexpr int a[1] = {25};
int main() CERASTES_ENSURES(r, r == 1)
{
    return g((std::conditional_t<a[0] < typename std::make_signed<int>::type(sizeof(std::string)), long, int>{}));
}
