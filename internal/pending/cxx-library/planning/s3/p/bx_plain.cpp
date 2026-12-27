#include <string>
#include <cerastes.h>
static_assert(_GLIBCXX_RELEASE == 16, "x");
int f()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
int main() { return f() - 1; }
