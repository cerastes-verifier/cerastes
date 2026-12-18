// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_array_alias_dead_branch.c
// Pins: the same check(0) outside the branch fails: the dead-branch twin's verdict rests on the branch, not on the check
// Pre-registered from record 0075 item 11 (e) (Audit C2's should-fix 4) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = "abc";

int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && r == 0)
{
  const char *p = "abc";
  const char *q = K;
  if (p == q && s == p) {
    return 1;
  }
  CERASTES_CHECK(0);  // <- here
  return 0;
}

int main(void)
{
  char buf[4] = "abc";
  return f(buf);
}
