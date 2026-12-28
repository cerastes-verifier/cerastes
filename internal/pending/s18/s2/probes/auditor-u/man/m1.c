#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

static int unary_minus(int x) CERASTES_REQUIRES(x > -100) CERASTES_ENSURES(r, r == -x) { return -x; }
static int plus(int x) CERASTES_REQUIRES(x < 100) CERASTES_REQUIRES(x > -100) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
enum neg { MINUS = -3, ZERO = 0, BIG = 7 };

int later_address(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = have && n->next != NULL && n->next->value > 0;
  int *q = &have;
  *q = 3;
  return v;
}
int fn_flag(struct node *n, int (*fp)(int))
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int (*gp)(int) = unary_minus;
  int v = fp && n->next != NULL && n->next->value > 0;
  v = (fp == gp) && n->next != NULL && n->next->value > 0;
  v = (fp != NULL) && n->next != NULL && n->next->value > 0;
  v = (fp == plus) && n->next != NULL && n->next->value > 0;
  v = (!fp) || (n->next != NULL && n->next->value > 0);
  return v;
}
int enums(struct node *n, enum neg e, enum neg g)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = e == MINUS && n->next != NULL && n->next->value > 0;
  v = e != g && n->next != NULL && n->next->value > 0;
  v = e < g && n->next != NULL && n->next->value > 0;
  v = e && n->next != NULL && n->next->value > 0;
  v = (int)e > -2 && n->next != NULL && n->next->value > 0;
  v = e == -3 && n->next != NULL && n->next->value > 0;
  return v;
}
int consts(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  const int c = have;
  const int one = 1;
  int v = c && n->next != NULL && n->next->value > 0;
  v = one && n->next != NULL && n->next->value > 0;
  v = 1 && n->next != NULL && n->next->value > 0;
  v = 0 || (n->next != NULL && n->next->value > 0);
  v = true && n->next != NULL && n->next->value > 0;
  v = ((void)have, 1) && n->next != NULL && n->next->value > 0;
  return v;
}
int widths(struct node *n, long long ll, unsigned long ul, unsigned char uc, signed char sc, unsigned short us, unsigned u, int k, _Bool b)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = ll > 5 && n->next != NULL && n->next->value > 0;
  v = ul > 5 && n->next != NULL && n->next->value > 0;
  v = uc > 5 && n->next != NULL && n->next->value > 0;
  v = sc < -5 && n->next != NULL && n->next->value > 0;
  v = us == uc && n->next != NULL && n->next->value > 0;
  v = u > uc && n->next != NULL && n->next->value > 0;
  v = ul > u && n->next != NULL && n->next->value > 0;
  v = ll > u && n->next != NULL && n->next->value > 0;
  v = ll > k && n->next != NULL && n->next->value > 0;
  v = u > -1 && n->next != NULL && n->next->value > 0;
  v = ul == -1 && n->next != NULL && n->next->value > 0;
  v = k > -2147483647 - 1 && n->next != NULL && n->next->value > 0;
  v = b == 1 && n->next != NULL && n->next->value > 0;
  v = b > 0 && n->next != NULL && n->next->value > 0;
  v = (k > 0) == b && n->next != NULL && n->next->value > 0;
  v = (k > 0) != (u > 0) && n->next != NULL && n->next->value > 0;
  v = (k > 0) < (u > 0) && n->next != NULL && n->next->value > 0;
  v = (bool)k && n->next != NULL && n->next->value > 0;
  v = (long)k == ll && n->next != NULL && n->next->value > 0;
  v = (int)uc && n->next != NULL && n->next->value > 0;
  v = (k) && n->next != NULL && n->next->value > 0;
  v = +k > 0 && n->next != NULL && n->next->value > 0;
  v = - -3 < k && n->next != NULL && n->next->value > 0;
  v = -(-3) < k && n->next != NULL && n->next->value > 0;
  v = !!k && n->next != NULL && n->next->value > 0;
  v = (!k) == 0 && n->next != NULL && n->next->value > 0;
  v = !!(k > 0 && u > 0) == true && n->next != NULL && n->next->value > 0;
  return v;
}
int pointers(struct node *n, struct node *m, int *p, const char *s, struct node **w)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES(m == NULL || cerastes_owns_block(m))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  int v = m && n->next != NULL && n->next->value > 0;
  v = m != NULL && n->next != NULL && n->next->value > 0;
  v = p != 0 && n->next != NULL && n->next->value > 0;
  v = NULL == p || (n->next != NULL && n->next->value > 0);
  v = s && n->next != NULL && n->next->value > 0;
  v = !s || (n->next != NULL && n->next->value > 0);
  v = w && n->next != NULL && n->next->value > 0;
  v = (n != NULL && p != NULL) && n->next != NULL && n->next->value > 0;
  v = (n != NULL || p != NULL) && n->next != NULL && n->next->value > 0;
  v = n && n->next && n->next->value;
  v = !n || (n->next && n->next->value);
  v = !(n == NULL || p == NULL) && n->next && n->next->value;
  return v;
}
int scopes(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  {
    int have = 2;
    v = have > 1 && n->next != NULL && n->next->value > 0;
  }
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 1 && (n == NULL || cerastes_owns_block(n)))
  CERASTES_DECREASES(1 - i)
  for (i = have && n->next != NULL && n->next->value > 0; i < 1; i++) {
    int j = i;
    v = j && have;
  }
  if (have)
    v = have > 2 && n->next != NULL && n->next->value > 0;
  else
    v = have < 2 && n->next != NULL && n->next->value > 0;
  do {
    int z = have;
    v = z && n->next != NULL && n->next->value > 0;
  } while (0);
  switch (have) {
  case 1: {
    v = have > 0 && n->next != NULL && n->next->value > 0;
    break;
  }
  case 2: {
    int y = have;
    v = y && n->next != NULL && n->next->value > 0;
  }
  default: {
    v = have && n->next != NULL && n->next->value > 0;
  }
  }
  if (have && n->next != NULL && n->next->value > 0)
    v = 3;
  else if (have > 3 && n->next != NULL && n->next->value > 1)
    v = 4;
  return v;
}
int unset(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int have;
  if (c) {
    have = 1;
  } else {
    have = 0;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int jumps(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (have > 5) {
    goto out;
  }
  v = have && n->next != NULL && n->next->value > 0;
  if (v) {
    goto out;
  }
  have = 3;
out:
  v = have && n->next != NULL && n->next->value > 0;
  return v;
}
void nothing(struct node *n, int have, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  have ? (void)(n->next != NULL && n->next->value > 0) : (void)0;
  have ? (c ? (void)(n->next != NULL && n->next->value > 0) : (void)0) : (void)(c && n->next != NULL && n->next->value > 1);
  have && n->next != NULL && (n->next->value = 1);
  have && n->next != NULL ? (void)(n->next->value = 1) : (void)(have = 0);
  (void)have, (void)(c && n->next != NULL && n->next->value > 0);
}
