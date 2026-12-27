#include <cerastes.h>
#include <stddef.h>

void look(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 1)
{
  keep_char(&s[1]);
  keep_char(&s[1]);
  look(s);
}
