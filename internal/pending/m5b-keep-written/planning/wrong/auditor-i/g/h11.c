#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 0; { extern int g(int k, int (*q)[k]); } (void)x;
  return n;
}
int main(void) { return f(1); }
