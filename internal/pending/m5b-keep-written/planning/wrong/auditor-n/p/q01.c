#include <cerastes.h>
enum { SZ = 4, HALF = SZ / 2 };
#define ARR_LEN(a) (sizeof(a) / sizeof((a)[0]))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  int a[SZ] = {0}; a[HALF] = 3; return a[HALF] + (int)ARR_LEN(a);
}
int main(void) { return f(1) == 7 ? 0 : 1; }
