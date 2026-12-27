#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n + 1) { case __builtin_strcmp("c", "a"): return 2; default: return 0; }
}
int main(void) { return f(1); }
