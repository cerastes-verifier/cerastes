#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[__builtin_constant_p(n) ? n++ : 3])0)[0][0]);
  return n;
}
int main(void) { return f(1); }
