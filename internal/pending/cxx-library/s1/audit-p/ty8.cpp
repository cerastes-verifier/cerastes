#include <cstdlib>
#include <type_traits>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 2)
{
    return std::is_nothrow_invocable_v<decltype(&std::labs), long> ? 1 : 2;
}
int main() { return f(); }
