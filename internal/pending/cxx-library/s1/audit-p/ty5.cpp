#include <stdlib.h>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 2)
{
    return __is_same(decltype(&malloc), void* (*)(unsigned long) noexcept) ? 1 : 2;
}
int main() { return f(); }
