// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L46
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_inv_read.c
// Pins: F18 (i-b) and (i-b2) (question 2209, M8): a loop invariant that reads a member of an element of an allocated array of structures. The allocation is refused too, for a literal count (record 0065 item 1) and for a count in a variable (items 1 and 20); the invariant's own refusal is the pointer form `a[0].x` of record 0064 item 10, which a quantifier over members draws as well (forall_struct_loop_reject.c)
// Pre-registered (M4.8 session 2), before this file's first run: the four rows that the probes internal/pending/s20/f18/f18_i_b.c and f18_i_b2.c draw on this session's build, both modes
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int x;
  int y;
};

int literal_count(void)
{
  struct s *a = (struct s *)malloc(3 * sizeof(struct s));  // <- here
  if (a == NULL) {
    return 0;
  }
  a[0].x = 1;
  a[0].y = 2;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[0].x == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  CERASTES_CHECK(a[0].x == 1);
  free(a);
  return 0;
}

int variable_count(void)
{
  size_t n = 3;
  struct s *a = (struct s *)malloc(n * sizeof(struct s));  // <- here
  if (a == NULL) {
    return 0;
  }
  a[0].x = 1;
  a[0].y = 2;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[0].x == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  CERASTES_CHECK(a[0].x == 1);
  free(a);
  return 0;
}
