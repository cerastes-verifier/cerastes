// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the read side of a pointer local that holds a literal: `const char *q = "abc"; f(q)` for a parameter with `cerastes_reads(*s)` in `requires` and `ensures` verifies, and the check of what f read (97) holds
// Pre-registered from record 0075 item 10 ((k), session 6 pins of the re-read FIX5's issue 2, question 640), before any run: verified in both modes (the auditor's probe of the re-read FIX5: exit 0)
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == *s)
{
  return *s;
}

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *q = "abc";
  int v = f(q);
  CERASTES_CHECK(v == 97);
  return v - 97;
}
