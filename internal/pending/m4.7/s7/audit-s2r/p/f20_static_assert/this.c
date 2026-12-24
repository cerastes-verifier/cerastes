#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int ok(int x) { static_assert(sizeof(int) == 4); return x; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(x == 3);
    return x - 3;
}
