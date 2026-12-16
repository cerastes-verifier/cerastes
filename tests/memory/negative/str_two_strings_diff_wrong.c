// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/str_two_strings_diff.c
// Pins: 0075 item 5 (distinct ghost formals): diff("ab", "x") is 1, 2 is claimed (a formal shared between the two strings would give 0)
// Pre-registered from record 0075 item 5 (Part B), before any run: check at the marked line; question 160 correction (b3 run, time: 116 s a run at -j 5): diff is declared only (its body, two calls of my_strlen, is verified by the twin str_two_strings_diff.c); the line moved from L36 to L18, the check and its reason are unchanged; the first array is 3 bytes ("ab", the claim d == 2 against 1) to shorten the run
#include <cerastes.h>
#include <stddef.h>

size_t diff(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_strlen(b) <= cerastes_strlen(a))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(a) - cerastes_strlen(b));

size_t use_diff(void)
{
  char x[3] = "ab";
  char y[2] = "x";
  size_t d = diff(x, y);
  CERASTES_CHECK(d == 2);  // <- here
  return d;
}
