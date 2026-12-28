#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r < 0)
{
    return std::abs(-2147483647 - 1);
}
int main() { return f() < 0 ? 0 : 1; }
