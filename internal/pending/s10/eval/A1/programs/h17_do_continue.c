// H17: as h17_do_cond with a continue
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  CERASTES_INVARIANT(n == 0)
  CERASTES_DECREASES(1 - n)
  do {
    int x = 1;
    p = &x;
    if (n == 0) {
      continue;
    }
    n = 0;
  } while (*p != 1);
  return n;
}
