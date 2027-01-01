#include <cerastes.h>
enum { A = 5 };
static int f(void)
    CERASTES_REQUIRES(sizeof(enum { A = 0 }) == 4)
    CERASTES_ENSURES(r, r == 0)
{
    int a[1] = {0};
    return a[A];
}
int main(void) { return f(); }
