#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] _Bool ok(int x) { return x < (int)sizeof(int[4]); }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
