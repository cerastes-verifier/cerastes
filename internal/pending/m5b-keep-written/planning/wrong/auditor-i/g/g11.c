#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = __builtin_choose_expr(1, 3, sizeof(int[n++])); (void)x;
  return n;
}
int main(void) { return f(1); }
