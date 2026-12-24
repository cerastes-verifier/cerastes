#include <cerastes.h>
#include <stddef.h>
constexpr int N = 10;
[[cerastes::pure]] bool ok(int x) { return x < N; }
int main()
{
    int x = 3;
    CERASTES_CHECK(ok(x));
    return x - 3;
}
