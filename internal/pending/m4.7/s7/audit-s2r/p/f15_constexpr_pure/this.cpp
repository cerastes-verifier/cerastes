#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] constexpr bool ok(int x) { return x < 10; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
