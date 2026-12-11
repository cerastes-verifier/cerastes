// expect: rejected spec_only_dependent_statement @ L14
// expect: rejected spec_only_dependent_statement @ L18
// expect: rejected spec_only_dependent_statement @ L20
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) (a ghost statement is never the unbraced body of an `if`, `else` or loop: another compiler would see an empty body): the fork refuses all three (EDG's error `spec_only_dependent_statement`)
// Pre-registered from record 0074 (Part G), before any run: three EDG errors `spec_only_dependent_statement`, one per marked line (the tag is the fork's `ec_spec_only_dependent_statement`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  if (x > 0)
    CERASTES_GHOST(int a = 0);  // <- here
  if (x > 1) {
    x = 1;
  } else
    CERASTES_GHOST(int b = 0);  // <- here2
  while (x > 5)
    CERASTES_GHOST(int c = 0);  // <- here3
  return x;
}
