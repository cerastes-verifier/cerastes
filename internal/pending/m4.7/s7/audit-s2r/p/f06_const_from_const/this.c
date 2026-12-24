#include <cerastes.h>
#include <stddef.h>
static const int N = 10;
static const int M = sizeof(int) + 3;
[[cerastes::pure]] _Bool ok(int x) { return x < M; }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
