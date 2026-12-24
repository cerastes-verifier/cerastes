#include <cerastes.h>
#include <stddef.h>
#include <limits>
[[cerastes::pure]] bool ok(int x) { return x < std::numeric_limits<int>::max(); }
int main()
{
    int x = 3;
    CERASTES_CHECK(x == 3);
    return x - 3;
}
