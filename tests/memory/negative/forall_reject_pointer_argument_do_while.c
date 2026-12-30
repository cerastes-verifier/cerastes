// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L40
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: in the invariant of a `do ... while (0)`, a quantifier with an argument that compares a pointer (`p != NULL`, `!p`) is refused at its line, also as a top-level conjunct; `p` is compared after its object has ended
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

void compared(void)
{
  int a[2] = {1, 2};
  [[maybe_unused]] int *p = NULL;
  {
    int b = 1;
    p = &b;
    (void)b;
  }
  CERASTES_INVARIANT(cerastes_forall(flagged, a, 2, p != NULL))
  do {
  } while (0);
  (void)a[0];
  (void)p;
}

void negated(const int *p)
{
  int a[2] = {1, 2};
  CERASTES_INVARIANT(cerastes_forall(flagged, a, 2, !p))
  do {
  } while (0);
  (void)a[0];
  (void)p;
}
