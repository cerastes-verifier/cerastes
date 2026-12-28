#include <cstdlib>
#include <type_traits>
#include <cerastes.h>
enum { K = std::is_same_v<decltype(&std::labs), long (*)(long) noexcept> ? 1 : 2 };
int f() CERASTES_ENSURES(r, r == 2)
{
    return K;
}
int main() { return f(); }
