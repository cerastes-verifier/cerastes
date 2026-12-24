#include <cerastes.h>
#include <stddef.h>
static int one(void) { return 1; }
static const int N = sizeof(one());
[[cerastes::pure]] _Bool ok(int x) { return x < N; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
