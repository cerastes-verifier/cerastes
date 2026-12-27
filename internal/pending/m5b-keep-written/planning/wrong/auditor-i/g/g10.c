#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)__builtin_offsetof(struct S, b[n++]);
  return n;
}
int main(void) { return f(1); }
