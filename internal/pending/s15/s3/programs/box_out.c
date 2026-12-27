#include <cerastes.h>

struct box { int n[2]; };
int sum(void)
{
  static struct box B;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(i >= 0 && i <= 2 && s >= 0 && s <= i)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    if (B.n[i] == 1)
    {
      s = s + 1;
    }
    i = i + 1;
  }
  return s;
}

int main(void)
{
  int r = sum();
  return r - r;
}
