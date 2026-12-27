// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, a string buffer: a `char` range is lent after a callee kept part of one byte's share
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int look(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

// takes its cell whole and gives back the liveness cell only
void take_char(char *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const char *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n) && n > 2)
{
  keep_char(&s[1]);
  keep_char(&s[1]);
  int r = look(s, n);
  CERASTES_CHECK(r == s[0]);
  (void)r;
}

void owned(char *s, int n)
    CERASTES_REQUIRES(cerastes_owns_range(s, n) && n > 2)
{
  keep_char(&s[1]);
  keep_char(&s[1]);
  int r = look(s, n);
  CERASTES_CHECK(r == s[0]);
  (void)r;
}
