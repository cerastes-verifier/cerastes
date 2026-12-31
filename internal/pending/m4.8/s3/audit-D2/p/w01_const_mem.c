#include <cerastes.h>
struct acc { const int tag[2]; int balance; };
int a(struct acc *a) CERASTES_REQUIRES(cerastes_owns(*a) && a->tag[0] == 4) CERASTES_ENSURES(r, cerastes_owns(*a) && r == 4)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { a->balance = i; i = i + 1; }
  return a->tag[0];
}
int b(struct acc *a) CERASTES_REQUIRES(cerastes_owns(*a) && a->tag[0] == 4) CERASTES_ENSURES(r, cerastes_owns(*a) && r == 4)
{
  int i = 0; int loc[4];
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { loc[i] = i; i = i + 1; }
  return a->tag[0];
}
int c(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 7)
{
  static const int k[2] = {7, 8};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
  while (i < 2) { *q = i; i = i + 1; }
  return k[0];
}
int d(void) CERASTES_ENSURES(r, r == 7)
{
  const int k[2] = {7, 8}; int b[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
  while (i < 2) { b[i] = i; i = i + 1; }
  return k[0];
}
int e(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 4)
{
  const struct acc s = {{4, 5}, 6};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
  while (i < 2) { *q = i; i = i + 1; }
  return s.tag[0];
}
int f(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 7)
{
  const int k = 7; const int *p = &k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
  while (i < 2) { *q = i; i = i + 1; }
  return *p;
}
