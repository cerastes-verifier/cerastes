#include <cerastes.h>
#include <stddef.h>
#include <limits>
#include <type_traits>
[[cerastes::pure]] bool ok(int x) { return std::numeric_limits<int>::is_signed && x < 10 && std::is_same_v<int, int>; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
