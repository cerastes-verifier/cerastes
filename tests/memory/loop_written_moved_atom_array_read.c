// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (i), the second half (question 2209): a loop invariant reads an element of a member array through a written atom, cerastes_owns(*q), that the loop moves between two locals of a structure; the invariant names no value of either local
// Pre-registered (M4.8 session 2) from the outcomes of a probe of this program on this session's build, both modes, before this file's first run: verifies (record 0064's listed false alarm "an element of a moved written atom's array" does not show over two locals; over allocated blocks see negative/heap_struct_array_member_moved_read_false_alarm.c)
#include <cerastes.h>

struct s {
  int a;
  int v[2];
};

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 2)
{
  struct s x = {1, {2, 3}};
  struct s y = {1, {2, 4}};
  struct s *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q == &x || q == &y) && cerastes_owns(*q) && q->v[0] == 2)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q = (q == &x) ? &y : &x;
    i += 1;
  }
  return q->v[0];
}
