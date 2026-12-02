// expect: error check @ L24
// expect: error invariant-entry @ L36
// expect: error invariant-preserved @ L53
// mode: c23, c++20
// twin: tests/memory/ptr_step_loop.c
// Pins: 0065 item 6 (audit round B, finding 5 (c)): the twin of the walking pointer's RELATION, not only of the counter: after the loop q == &a[n] (one past the last element walked), so a check that q == &a[n - 1] fails (check); an invariant that puts the pointer one element ahead (q == &a[i + 1]) fails on entry (invariant-entry), and an invariant that never moves it (q == a) holds on entry and is not preserved by the step (invariant-preserved)
// Pre-registered from record 0065 item 6, before any run on the recomposed joined build; the lines of the two invariant rows are the invariant clauses
#include <cerastes.h>

int check_wrong(int n)
    CERASTES_REQUIRES(1 <= n && n <= 3)
    CERASTES_ENSURES(r, r == n)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i += 1;
  }
  CERASTES_CHECK(q == &a[n - 1]);  // <- here
  return i;
}

int ahead_wrong(int n)
    CERASTES_REQUIRES(0 <= n && n <= 2)
    CERASTES_ENSURES(r, r == n)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i + 1])  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i += 1;
  }
  return i;
}

int stuck_wrong(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == n)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == a)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i += 1;
  }
  return i;
}
