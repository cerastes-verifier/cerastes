#include <cerastes.h>
#define ZERO_INIT {0}
struct S{int a; int b[2];};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct S s = ZERO_INIT; int a[3] = ZERO_INIT; return s.a + a[0];
}
int main(void) { return f(1); }
