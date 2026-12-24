#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
[[cerastes::pure]] bool ok(int x) { return x < std::integral_constant<int, 7>::value; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
