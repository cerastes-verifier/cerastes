// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_annotation @ L56
// expect: rejected cerastes-unsupported_annotation @ L70
// expect: rejected cerastes-unsupported_annotation @ L82
// expect: rejected cerastes-unsupported_annotation @ L91
// expect: rejected cerastes-unsupported_annotation @ L100
// expect: rejected cerastes-unsupported_annotation @ L111
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: under `||` and in an arm of `?:`, in a loop invariant and in a `check`, a quantifier with an argument that compares a pointer is refused at its line; `p` is compared after its object has ended
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
typedef bool truth_t; /* the type of a comparison in this language */
#else
typedef int truth_t;
#endif

CERASTES_PURE bool flagged(int i, const int *a, int n, truth_t f)
{
  return !(0 <= i && i < n) || f || a[i] >= 0;
}

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void invariant_right_of_or(int c)
{
  int a[2] = {1, 2};
  [[maybe_unused]] int *p = NULL;
  {
    int b = 1;
    p = &b;
    (void)b;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(flagged, a, 2, p != NULL))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)p;
}

void invariant_arm(const int *p, int c)
{
  int a[2] = {1, 2};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(c > 0 ? cerastes_forall(flagged, a, 2, p != NULL) : 1)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)p;
}

void invariant_left_of_or(const int *p, int c)
{
  int a[2] = {1, 2};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(flagged, a, 2, p != NULL) || c > 0)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)p;
}

void check_right_of_or(const int *p, int c)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(c > 0 || cerastes_forall(flagged, a, 2, p != NULL));
  (void)a[0];
  (void)p;
  (void)c;
}

void check_arm(const int *p, int c)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(c > 0 ? cerastes_forall(flagged, a, 2, p != NULL) : 1);
  (void)a[0];
  (void)p;
  (void)c;
}

void check_left_of_or(const int *p, int c)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(cerastes_forall(flagged, a, 2, p != NULL) || c > 0);
  (void)a[0];
  (void)p;
  (void)c;
}

void check_selected_array(const int *p, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  int a[2] = {1, 2};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, q == NULL ? p : a, 2));
  (void)a[0];
  (void)p;
  (void)q;
  (void)c;
}
