#include <cerastes.h>
#include <stdlib.h>

struct N {
  int *q;
};

int addr_of_local(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(cerastes_owns_block(&x))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return x;
}

int local_array(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int a[2] = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(cerastes_owns_block(a))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return a[0];
}

int local_member(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  struct N s = {NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(cerastes_owns_block(&s.q))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return s.q == NULL ? 0 : 1;
}
