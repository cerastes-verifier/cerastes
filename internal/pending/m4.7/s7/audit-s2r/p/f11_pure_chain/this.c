#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] _Bool a(int x) { return x < 10; }
[[cerastes::pure]] _Bool ok(int x) { return a(x) && a(x + 1); }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
