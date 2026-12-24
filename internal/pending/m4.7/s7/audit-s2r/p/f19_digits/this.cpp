#include <cerastes.h>
#include <stddef.h>
#include <limits>
[[cerastes::pure]] bool ok(int x) { return x < std::numeric_limits<int>::digits; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
