// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 15 (Audit X should-fix 3 (c)): `(void)(g = e)` as a ghost statement is not the simple assignment `g = e`, for the class as for the C spelling (probe on frozen/x4: `CERASTES_GHOST((void)(g = cerastes_seq_of(int, 2)));` and `(void)(g = 2)` give `cerastes-ghost`, "a ghost statement that is not a simple assignment")
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one rejection `cerastes-ghost` at the statement
#include <cerastes.h>
#include <stddef.h>

void void_assignment(void)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(1));
  CERASTES_GHOST((void)(g = cerastes::seq<int>(2)));  // <- here
  CERASTES_CHECK(g.size() == 1);
}
