#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = 0; p = (void*)(int (*)[n++])p; (void)p;
  return n;
}
int main(void) { return f(1); }
