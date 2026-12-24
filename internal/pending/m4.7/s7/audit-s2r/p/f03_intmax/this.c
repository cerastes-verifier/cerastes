#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] _Bool ok(int x) { return x < INT_MAX; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
