#include <cstdlib>
#include <cerastes.h>
enum { K = __is_same(decltype(&::labs), long (*)(long) noexcept) ? 1 : 2 };
int f() CERASTES_ENSURES(r, r == 2)
{
    return K;
}
int main() { return f(); }
