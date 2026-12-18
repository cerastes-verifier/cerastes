// expect: rejected cerastes-string @ L23
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg_offset.c
// Pins: "abc" + 4 points one past the terminator: no string starts there, so a pointer past the terminator as a string argument is refused. CORRECTED under question 160 (orchestrator's decision, C1's first run on frozen/c1): this line was `error out-of-bounds @ L23` (pre-registered); the build refuses it with `rejected cerastes-string` at the call
// Pre-registered from record 0075 items 6 (i) and 10 (Part C1), before any run: out-of-bounds at the marked line (the row 0 <= offset <= length, as item 6 (ii)'s s + i); now: rejected cerastes-string at the marked line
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

size_t beyond(void)
{
  return my_strlen("abc" + 4);  // <- here
}
