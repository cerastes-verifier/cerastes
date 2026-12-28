#include <cerastes.h>
#include <stddef.h>
struct S{int a; int *p;}; static struct S gs = {0, NULL};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct S s = {1, NULL}; int *q = NULL; q = (void*)0; q = 0; return s.a;
}
int main(void) { return f(1); }
