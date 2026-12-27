// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_obj_local_loop_owns_write.c
// Pins: record 0078 item 2, "A listed limit" (Audit L's second re-read, F2; fail closed, a correct program; home: M8): a loop that
// says `cerastes_reads(*c)`, ASSIGNS `c` in its body, writes through `c` and stands in the scope of a `const` local of the same type
// whose address is taken is `permission` at the store, though `c` never points at it: the invariant lets it, and a write needs
// `write`.  A loop that does not assign `c` is not concerned.
// The way out: `cerastes_owns(*c)`, which is what such a loop does, or the objects named beside the atom
// (`c == &x || c == &y`); both are in the twin.
#include <cerastes.h>
#include <stddef.h>

int two(int n)
    CERASTES_REQUIRES(0 <= n && n <= 8)
{
  const int k = 2;
  const int *kp = &k;
  int x = 1;
  int y = 1;
  int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    *c = i;  // <- here
    c = &y;
  }
  x = 3;
  return *kp;
}
