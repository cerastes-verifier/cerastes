#include <cerastes.h>
struct T { int n; int a[4]; };
struct U { int k; int b[4]; };
int same(void) CERASTES_ENSURES(r, r == 3)
{
  struct T t = {0, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i += 1; }
  return t.a[2];
}
int other(void) CERASTES_ENSURES(r, r == 3)
{
  struct T t = {0, {1, 2, 3, 4}};
  struct U u = {0, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; t.a[1] = i; i += 1; }
  return u.b[2];
}
int plain(void) CERASTES_ENSURES(r, r == 3)
{
  struct T t = {0, {1, 2, 3, 4}};
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; t.a[1] = i; i += 1; }
  return a[2];
}
