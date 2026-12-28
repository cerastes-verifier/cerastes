#include <cerastes.h>
struct S{int a; long d; int *p; _Bool b;}; static struct S gs = {0, 0, 0, 0}; static struct S gt = {.b = 1};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct S s = {0, 0, 0, 0}; struct S t = {1, 2L, (void*)0, 1}; return s.a + t.a;
}
int main(void) { return f(1); }
