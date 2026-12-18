// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ folds strlen("literal") (refused, go-c1.md D5, M8)
// Pins: vlibc's strlen three times on "ab" in one function (C only: C++ folds strlen of a literal): the holder holds three equal-content occurrences and lends one of them: the lent amount is capped by that occurrence's own group share (item 10 (i))
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/s3.c, verbatim shape) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
size_t f(void)
    CERASTES_ENSURES(r, r == 6)
{
  size_t a = strlen("ab");
  size_t b = strlen("ab");
  size_t c = strlen("ab");
  return a + b + c;
}
