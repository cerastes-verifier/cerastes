// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg.c
// Pins: vacuity of program_start's literal rows: a main that holds a literal block has CERASTES_CHECK(false) after the call; the rows are satisfiable, so the check fails (S61 (b) s61_b_chain_vacuity_fail)
// Pre-registered from record 0075 items 8 and 9 (program_start) (Part C1), before any run: check at the marked line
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

int main(void)
{
  size_t n = my_strlen("abc");
  (void)n;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
