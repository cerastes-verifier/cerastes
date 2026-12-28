// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_expression @ L63
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L92
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_alias.c
// Pins: 0082 item 1 (F1b): a quantifier over members in a loop invariant takes no pointer variable, whether it points to a heap structure or is a local alias of a parameter's range (the loop carries only the ranges of its function's parameters and the named arrays: record 0064 item 10; M8), and no parameter that only a structure atom (`owns(*p)`), one member (`reads(p->x)`) or no atom at all holds; a check takes both (forall_struct_check_alias.c)
// Pre-registered from record 0082 item 1 and record 0064 item 10, before the code: rejected; after the first run (question 160): `no_atom` and `one_member` came from forall_struct_loop_unframed.c, whose pre-registration had them as `permission`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_le_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k].y;
}

int on_heap(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) {
    return -1;
  }
  h->x = 1;
  h->y = 2;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_le_y, h, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  free(h);
  return 0;
}

int by_alias(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].x <= p[0].y && p[1].x <= p[1].y)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  struct P *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_le_y, q, 2))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return q[0].x - q[0].x;
}

void cell_only(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->x <= p->y)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_le_y, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

void no_atom(const struct P *p, int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_is_zero, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}

void one_member(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(p->x) && p->x == 0)
    CERASTES_ENSURES(cerastes_reads(p->x))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_is_zero, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}
