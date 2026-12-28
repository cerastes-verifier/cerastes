#include <cerastes.h>
#include <atomic>
#include <functional>
#include <string>
#include <type_traits>
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long k) CERASTES_ENSURES(r, r == 2) { return 2; }
int g(unsigned k) CERASTES_ENSURES(r, r == 3) { return 3; }
int gp(int* k) CERASTES_ENSURES(r, r == 1) { return 1; }
int gp(unsigned* k) CERASTES_ENSURES(r, r == 3) { return 3; }
#include <utility>
namespace n { int plus(int k) CERASTES_ENSURES(r, r == k) { return k; } }
int main() CERASTES_ENSURES(r, r == 1)
{
    int x = 0;
    int m = 0;
    return g((std::conditional_t<n::plus < n::plus || (sizeof(std::string) == 24), int, long>{/**/}));
}
