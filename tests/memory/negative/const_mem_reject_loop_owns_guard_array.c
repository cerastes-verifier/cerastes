// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_range_guard_member.c
// Pins: 0064 item 15 (M8) in S15's form: `owns` in a loop invariant on a structure with a `const` array member under a guard that reads memory is refused, here with a false claim (question 2314: the guard `a[0] == 0 ||` is false, the object is not held)
// Pre-registered (M4.8) as `error permission` at the clause; the first run on the joined tree refused the form, fail closed, and the line says that
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
};

void of_array(struct rec *r, const int *a)
    CERASTES_REQUIRES(cerastes_live(r) && cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_live(r) && cerastes_reads_range(a, 2))
{
  (void)a;
  struct rec *c = r;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == r)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c != NULL) {
      i++;
    }
  }
}
