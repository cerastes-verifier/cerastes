#include <cerastes.h>
#include <stddef.h>
static const int N = 10;
[[cerastes::pure]] _Bool ok(int x) { return x < N; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
