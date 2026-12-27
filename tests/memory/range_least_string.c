// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, a string atom: a `cerastes_string` callee is lent a string parameter after a callee kept part of one character's share
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

void look(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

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

void borrowed(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 2)
{
  keep_char(&s[1]);
  keep_char(&s[1]);
  look(s);
}

void owned(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) > 2)
{
  keep_char(&s[1]);
  keep_char(&s[1]);
  look(s);
}
