// expect: rejected cerastes-unsupported_statement @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (owed by Part G, Audit F): a real `goto` jumps past a ghost local's initializer, then a `check` names the local: the front end accepts it (a warning only; the fork's S5 suppresses the diagnostic for a spec-only variable) and the encoder must not assume the local is initialized on the path that skips its declaration. Refused or a failure, never verified
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` after the label (the verdict if the encoder leaves the skipped local unassigned); item 15 allows a refusal instead (`rejected cerastes-ghost` at the declaration or the `goto`): the orchestrator's relay of what Part G builds corrects this by hand, with the reason written here (question 160) | CORRECTED after the first run on g1 (question 160): the build refuses the program at the `goto` (L14, the existing reader of decision 0012 owns a jump past a declaration: "a goto to done that jumps past the declaration of g is not supported"), which record 0074 item 15 allows ("refused or a failure, never verified"); the expect line names that refusal, not the `check` failure
#include <cerastes.h>
#include <stddef.h>

int skip(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
{
  if (x > 5) {
    goto done;
  }
  CERASTES_GHOST(int g = x);
  CERASTES_CHECK(g == x);
done:
  CERASTES_CHECK(g == x);  // <- here
  return x;
}
