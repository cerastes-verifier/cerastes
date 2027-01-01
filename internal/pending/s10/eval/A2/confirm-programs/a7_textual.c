#include <cerastes.h>
#include <stddef.h>
enum { N = 1 };
typedef void k1_t(int x) CERASTES_REQUIRES(x >= N);
void impl(int x) CERASTES_REQUIRES(x >= 1) { int y = 10 / x; }
int main(void)
{
    enum { N = 0 };
    typedef void k2_t(int x) CERASTES_REQUIRES(x >= N);
    k1_t *a = impl;
    k2_t *h = a; // BAD 1
    h(0);
    return 0;
}
