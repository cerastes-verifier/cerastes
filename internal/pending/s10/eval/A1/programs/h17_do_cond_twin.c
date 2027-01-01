// H17 twin: the read stands in the body: must verify
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  int c = 0;
  CERASTES_INVARIANT(n == 0)
  CERASTES_DECREASES(1 - n)
  do {
    int x = 1;
    p = &x;
    c = *p;
  } while (c != 1);
  return n;
}
