// expect: error invariant-preserved @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_ghost_loop.cpp
// Pins: 0074 items 12, 15 and 5: the invariant claims the last element is `i` (it is `i - 1`): holds at entry (guarded by `i == 0 ||`), not preserved
// Pre-registered from record 0074 (Part X), before any run: one error, `invariant-preserved` at the invariant line
#include <cerastes.h>
#include <stddef.h>

void fill_seq(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int i = 0;
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>());
  CERASTES_INVARIANT(0 <= i && i <= n && g.size() == i && (i == 0 || g[i - 1] == i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(g = g + cerastes::seq<int>(i));
    i = i + 1;
  }
  CERASTES_CHECK(g.size() == n);
}
