// what the caller of a strchr-style function needs for `strlen(p)`: the tail of its own string at the result's offset
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

char *find(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

size_t rest(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r <= cerastes_strlen(s))
{
    char *p = find(s, c);
    if (p == NULL)
    {
        return 0;
    }
    size_t i = (size_t)(p - s);
    return strlen(s + i);
}
