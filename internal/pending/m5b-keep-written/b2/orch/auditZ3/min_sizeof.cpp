#include <cerastes.h>
#include <string>
#include <type_traits>
namespace n { int pair(int k) CERASTES_ENSURES(r, r == k) { return k; } }
int main() CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::conditional_t<n::pair != n::pair || n::pair < n::pair || (sizeof(std::string) == 24), int, long>{});
}
