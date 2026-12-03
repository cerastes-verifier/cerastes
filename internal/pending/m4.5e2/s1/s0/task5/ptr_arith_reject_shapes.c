// expect: rejected cerastes-array_address_null_test @ L32
// expect: rejected cerastes-array_address_null_test @ L40
// expect: rejected cerastes-array_address_null_test @ L45
// expect: rejected cerastes-return_local_address @ L51
// expect: rejected cerastes-return_local_address @ L57
// expect: rejected cerastes-self_comparison @ L62
// expect: rejected cerastes-self_comparison @ L67
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_expression @ L77
// expect: rejected cerastes-unsupported_expression @ L82
// expect: rejected cerastes-unsupported_expression @ L87
// expect: rejected cerastes-unsupported_expression @ L94
// expect: rejected cerastes-unsupported_expression @ L99
// expect: rejected cerastes-unsupported_expression @ L104
// expect: rejected cerastes-unsupported_expression @ L109
// expect: rejected cerastes-array_address_null_test @ L114
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 items 2, 5 and 7 (the compiler cells of Step 0, build/m4.5e2/s0/cells-table.txt): the shapes the compilers warn about are rejected, one row per function: a + 1 in a truth test, p + 1 != NULL and !(p + 1) (GCC -Waddress at -Wall, both modes) are array_address_null_test as &p[i] is; return a + 1; and return &a[0] + 1; of a local array are return_local_address in both modes; p + 1 == p + 1 and p < p are self_comparison; an ordering against a null constant (p < NULL, p <= NULL, NULL < p, p < (int *)0) is unsupported_expression in both modes (cerastes' front end accepts it in C++ too, P86 (e)); a pure function's application in code with p + 1 as its pointer argument stays refused until Part C even though pick does not read through it (record item 7's last bullet; the tag is the closest sibling's, forall_reject_base_arithmetic.c, to be decided at the joined run). frontend-warning rows (returning_ptr_to_local_variable for the two returns, a constant-condition warning for the truth test) are NOT registered: the joined run decides; and the row parameter's forms (question 474: only m + i is built): m - i, m1 - m2 and m1 < m2 are unsupported_expression (rejected by the encoder at the C line, M8; the tag is decided at the joined run), and m + 1 != NULL is array_address_null_test as p + 1 != NULL is
// Pre-registered from record 0065 items 2, 5 and 7 (as filed), before any run: rejected
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}

int truth(void)
{
  int a[3] = {1, 2, 3};
  if (a + 1) {  // <- here
    return a[0];
  }
  return 0;
}

int ne_null(int *p)
{
  return p + 1 != NULL;  // <- here
}

int not_plus(int *p)
{
  return !(p + 1);  // <- here
}

int *return_plus(void)
{
  int a[3] = {1, 2, 3};
  return a + 1;  // <- here
}

int *return_addr_plus(void)
{
  int a[3] = {1, 2, 3};
  return &a[0] + 1;  // <- here
}

int self_eq(int *p)
{
  return p + 1 == p + 1;  // <- here
}

int self_lt(int *p)
{
  return p < p;  // <- here
}

int lt_null(int *p)
{
  return p < NULL;  // <- here
}

int le_null(int *p)
{
  return p <= NULL;  // <- here
}

int null_lt(int *p)
{
  return NULL < p;  // <- here
}

int lt_zero_cast(int *p)
{
  return p < (int *)0;  // <- here
}

int use_pure(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  return pick(p + 1, 0);  // <- here
}

void row_minus_int(int m[][3], int i)
{
  (void)(m - i);  // <- here
}

long row_difference(int m1[][3], int m2[][3])
{
  return m1 - m2;  // <- here
}

int row_order(int m1[][3], int m2[][3])
{
  return m1 < m2;  // <- here
}

int row_not_null(int m[][3])
{
  return m + 1 != NULL;  // <- here
}
