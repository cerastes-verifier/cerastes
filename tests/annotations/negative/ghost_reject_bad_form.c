// expect: rejected wrong_entity_for_attribute @ L13
// expect: rejected spec_only_bad_form @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 and 14 (i): `G` that is no declaration of variables, expression or function definition (a `typedef`, an `if` statement): the fork refuses both (EDG's error `spec_only_bad_form`)
// Pre-registered from record 0074 (Part G), before any run: two EDG errors `spec_only_bad_form`, one per marked line (UNSURE for the `if`: it may be a syntax error with another tag); the first run may correct an expect line by hand (question 160) with the reason written in this header | CORRECTED after the first run on g1 (question 160): for `typedef int myint` the front end reports its own #1835 `wrong_entity_for_attribute` (attribute "cerastes::ghost" does not apply here) at L13, before the back end; the `if` at L14 is EDG's `spec_only_bad_form` (#3617), as pre-registered
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(typedef int myint);  // <- here
  CERASTES_GHOST(if (x > 0) { x = 1; });  // <- here2
  return x;
}
