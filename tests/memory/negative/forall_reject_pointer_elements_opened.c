// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L58
// expect: rejected cerastes-unsupported_annotation @ L69
// expect: rejected cerastes-unsupported_annotation @ L78
// expect: rejected cerastes-unsupported_annotation @ L86
// expect: rejected cerastes-unsupported_annotation @ L95
// expect: rejected cerastes-unsupported_annotation @ L106
// expect: rejected cerastes-unsupported_annotation @ L116
// expect: rejected cerastes-unsupported_annotation @ L126
// mode: c23, c++20
// twin: tests/memory/forall_pointer_elements_positions.c
// Pins: record 0086 item 8, question 2235 (the owner's (c)): in every position that item 8 opens, and in the `check` forms of them, a quantifier over pointer elements is refused at its line
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nn(int i, int *const *b, int n)
{
  return !(0 <= i && i < n) || b[i] != NULL;
}

void invariant_right_of_or(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (c > 0 || cerastes_forall(nn, b, i)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)b[0];
  (void)x;
  (void)c;
}

void invariant_arm(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (c > 0 ? cerastes_forall(nn, b, i) : 1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)b[0];
  (void)x;
  (void)c;
}

void invariant_left_of_or(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (cerastes_forall(nn, b, i) || c > 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)b[0];
  (void)x;
  (void)c;
}

void requires_left_of_or(int *const *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && (cerastes_forall(nn, p, 3) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(p, 3))
{
  (void)p;
  (void)c;
}

void ensures_left_of_or(int *const *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(p, 3) && (cerastes_forall(nn, p, 3) || c > 0))
{
  (void)p;
  (void)c;
}

CERASTES_PURE bool pure_ensures_left_of_or(int *const *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(nn, p, n) || !r)
{
  return n < 0 && p == NULL;
}

void do_once(void)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  CERASTES_INVARIANT(cerastes_forall(nn, b, 3))
  do {
    (void)x;
  } while (0);
  (void)b[0];
}

void check_right_of_or(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  CERASTES_CHECK(c > 0 || cerastes_forall(nn, b, 3));
  (void)b[0];
  (void)x;
  (void)c;
}

void check_arm(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  CERASTES_CHECK(c > 0 ? cerastes_forall(nn, b, 3) : 1);
  (void)b[0];
  (void)x;
  (void)c;
}

void check_left_of_or(int c)
{
  int x = 0;
  int *b[3] = {&x, &x, &x};
  CERASTES_CHECK(cerastes_forall(nn, b, 3) || c > 0);
  (void)b[0];
  (void)x;
  (void)c;
}
