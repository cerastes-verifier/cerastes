// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 12, 15 and 5: a ghost local of the class type kept by a loop with no memory (`g = g + cerastes::seq<int>(i)`, the copy assignment of the class), named in the invariant with its size and its last element (guarded by `i == 0 ||`: the row of `operator[]`); a ghost local copied from another, and compared
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_ghost_loop_wrong_element.cpp). UNSURE: the ghost assignment as a call of `operator=` over a by-value prvalue (item 12 (e): `ref_indirect` over a member call)
#include <cerastes.h>
#include <stddef.h>

void fill_seq(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int i = 0;
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>());
  CERASTES_INVARIANT(0 <= i && i <= n && g.size() == i && (i == 0 || g[i - 1] == i - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(g = g + cerastes::seq<int>(i));
    i = i + 1;
  }
  CERASTES_GHOST(cerastes::seq<int> h = g);
  CERASTES_CHECK(g.size() == n && h == g);
}
