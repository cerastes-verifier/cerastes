#include <cerastes.h>
#include <stddef.h>
#include <algorithm>
[[cerastes::pure]] int ok(int x) { return std::min(x, 3); }
int main()
{
    int x = 3;
    CERASTES_CHECK(x == 3);
    return x - 3;
}
