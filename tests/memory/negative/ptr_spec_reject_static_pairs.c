// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L38
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L50
// expect: rejected cerastes-unsupported_expression @ L57
// expect: rejected cerastes-unsupported_expression @ L68
// expect: rejected cerastes-unsupported_expression @ L79
// mode: c23, c++20
// twin: tests/memory/ptr_spec_static_neighbours.c
// Pins: 0065 items 1 and 7, question 478 as audit round C-a's finding 3 asked (the record says these stay refused; the audit saw them VERIFY when written alone): an ordering or a difference of two addresses inside ONE global or `static` object at constant offsets, in an annotation, is refused in every shape and in both modes, so that one expression has one verdict whatever its position: `&g[1] < &g[2]`, `g + 1 < g + 2` and `&g[3] - g == 3`, each alone in a `check`, as a later conjunct (`0 <= i && ...`) and in a loop invariant (nine rows). The front end folds such an operand to an integer constant, which the encoder cannot read as an address. Its non-refused neighbours, a local pointer against `g + 2` and `g + i < g + n` with variables, verify in the twin ptr_spec_static_neighbours.c
// Pre-registered from audit round C-a (finding 3) and edg-backend report 4's note that the encoder is to refuse the folded forms at one text, before any run on the joined build. UNSURE: the tag of every row (unsupported_expression is the folded form's in the audit's own words and in encode.cpp's `reject_static_address_pair`, which names it; C++ may fold less, and then the row comes from the same function), and the exact set of lines in C++ (all nine are expected in both modes; a mode that verifies one of them is the finding again)
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int alone_less(void)
{
  CERASTES_CHECK(&g[1] < &g[2]);  // <- here
  return g[0];
}

int alone_add(void)
{
  CERASTES_CHECK(g + 1 < g + 2);  // <- here
  return 0;
}

int alone_diff(void)
{
  CERASTES_CHECK(&g[3] - g == 3);  // <- here
  return 0;
}

int later_less(int i)
{
  CERASTES_CHECK(0 <= i && &g[1] < &g[2]);  // <- here
  return 0;
}

int later_add(int i)
{
  CERASTES_CHECK(0 <= i && g + 1 < g + 2);  // <- here
  return 0;
}

int later_diff(int i)
{
  CERASTES_CHECK(0 <= i && &g[3] - g == 3);  // <- here
  return 0;
}

int inv_less(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && &g[1] < &g[2])  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  return i;
}

int inv_add(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && g + 1 < g + 2)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  return i;
}

int inv_diff(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && &g[3] - g == 3)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i += 1;
  }
  return i;
}
