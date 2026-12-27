// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/range_least_string.c
// Pins: an element of the range is given away whole (`take`) before the lend, after a keeping call: the least share is nothing, so the lend fails at the call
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

// takes its cell whole and gives back the liveness cell only
void take(int *x)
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
  take_char(&s[2]);
  look(s); // <- here
}
