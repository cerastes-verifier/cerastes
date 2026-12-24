#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
[[cerastes::pure]] _Bool ok(int x) { return x < 'a' && x != INT32_MAX; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
