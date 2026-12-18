// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: four occurrences of "ab\0cd" lent at offsets 0, 2, 3 and 5 (the second is the embedded zero, the last the terminator): lengths 2, 0, 2, 0. Spelled &"ab\0cd"[n] (the `"ab\0cd" + n` spelling cannot be native-ok: clang -Wstring-plus-int; the wrong twin lit_equal3_offsets_wrong.c has it)
// Pre-registered from record 0075 item 10 (i) (Audit C1's g/v3.c) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t f(void)
    CERASTES_ENSURES(r, r == 4)
{
  size_t a = my_strlen("ab\0cd");
  size_t b = my_strlen(&"ab\0cd"[2]);
  size_t c = my_strlen(&"ab\0cd"[3]);
  size_t d = my_strlen(&"ab\0cd"[5]);
  return a + b + c + d;
}
