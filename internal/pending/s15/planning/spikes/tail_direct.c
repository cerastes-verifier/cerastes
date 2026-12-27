// the same, passing the result itself: what the string atom on a result must make work
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

char *find(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

size_t rest(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
    char *p = find(s, c);
    if (p == NULL)
    {
        return 0;
    }
    return strlen(p);
}
