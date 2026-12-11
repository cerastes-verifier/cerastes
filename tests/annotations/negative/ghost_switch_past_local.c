// expect: rejected cerastes-unsupported_statement @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (owed by Part G, Audit F): a `switch` jumps past a ghost local's initializer (EDG accepts a ghost declaration after a `case` label), then a `check` in the other case names the local: refused or a failure, never verified
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` in the second case; item 15 allows a refusal instead (`rejected cerastes-ghost` at the declaration): corrected by hand after the first run, with the reason written here (question 160) | CORRECTED after the first run on g1 (question 160): the build refuses the program at the `case` label (L18, decision 0012: "a case label that jumps over the declaration of g (line 15) is not supported"), which record 0074 item 15 allows ("refused or a failure, never verified"); the expect line names that refusal, not the `check` failure
#include <cerastes.h>
#include <stddef.h>

int pick(int x)
    CERASTES_REQUIRES(0 <= x && x < 2)
{
  switch (x) {
  case 0:
    CERASTES_GHOST(int g = 5);
    CERASTES_CHECK(g == 5);
    break;
  case 1:
    CERASTES_CHECK(g == 5);  // <- here
    break;
  default:
    break;
  }
  return x;
}
