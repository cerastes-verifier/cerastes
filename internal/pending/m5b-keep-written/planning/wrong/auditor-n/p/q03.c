#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 97)
{
  bool b = true; int *p = NULL; int *q = 0; char c = 'a'; return b && p == q ? c : 0;
}
int main(void) { return f(1) == 97 ? 0 : 1; }
