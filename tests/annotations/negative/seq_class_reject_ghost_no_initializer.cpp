// expect: rejected cerastes-ghost @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 items 13 and 15 (Audit X should-fix 3 (c)): a ghost local of the class type with no initializer is refused, as the C spelling's ghost local is (`the ghost local "g" without an initializer`; probe on frozen/x4: `CERASTES_GHOST(cerastes_seq(int) g);` and `CERASTES_GHOST(int g);` give `cerastes-ghost`)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one rejection `cerastes-ghost` at the declaration. Fails on frozen/x4 (it accepts the declaration as the empty sequence, audit-x/p/shapes_ok.cpp); expected refused from x5
#include <cerastes.h>
#include <stddef.h>

void no_initializer(void)
{
  CERASTES_GHOST(cerastes::seq<int> g);  // <- here
  CERASTES_CHECK(g.empty());
}
