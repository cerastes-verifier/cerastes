// the non-const twin of a strchr-style function: a result that points into the argument's string
#include <cerastes.h>
#include <stddef.h>

char *find(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))))
{
    size_t i = 0;
    CERASTES_INVARIANT(i <= cerastes_strlen(s))
    CERASTES_DECREASES(cerastes_strlen(s) - i)
    while (s[i] != 0)
    {
        if (s[i] == c)
        {
            return s + i;
        }
        i++;
    }
    return NULL;
}

char first_after(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
    char *p = find(s, c);
    if (p == NULL)
    {
        return 0;
    }
    return *p;
}
