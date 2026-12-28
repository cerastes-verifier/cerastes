// T-S (d): the ensures side: a placeholder conjunct is edited by hand to cerastes_strlen(r) == cerastes_strlen(s) - i
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

const char *tail(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_strlen(s) <= cerastes_strlen(s))
{
    return s + i;
}

size_t use_tail(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - i)
{
    const char *p = tail(s, i);
    return strlen(s + i);
}
