#include <cstdlib>
#include <cerastes.h>
static_assert(sizeof(std::abs(1L)) == sizeof(long), "abs(long) is declared");
int f()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
int main() { return f() - 1; }
