#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
{
  int c = K[i];
  (void)c;
  keep(p);
  *p = 3;
}

int main(void)
{
  return 0;
}
