// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L50
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: K is compared through the `const`: a table of `pos_fn` pointers is no `any_fn *const *` at an initializer, an assignment, `?:` or `==`
// Written from record 0076 item 10's last point (question 749) after its code, to pin forms that no test held (Audit K, S2)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int pos_fn(int x)
    CERASTES_REQUIRES(x > 0);
typedef int any_fn(int x);

static int need(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

static pos_fn *const ptab[2] = {need, need};

int at_initializer(void)
{
  any_fn *const *p = ptab;  // <- here
  return p != NULL;
}

int at_assignment(any_fn *const *p, pos_fn *const *b)
{
  p = b;  // <- second
  return p != NULL;
}

int at_conditional(int c, any_fn *const *a, pos_fn *const *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  any_fn *const *p = c ? a : b;  // <- third
  return p != NULL;
}

int at_equality(any_fn *const *a, pos_fn *const *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  return a == b;  // <- fourth
}
