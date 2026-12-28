// T-S (a),(b): a find result, strlen of the parameter at an offset stands in for strlen(p) (hand-tied in the Viper)
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

char *find(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

size_t rest(char *s, char c, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r <= cerastes_strlen(s))
{
    char *p = find(s, c);
    if (p == NULL)
    {
        return 0;
    }
    return strlen(s + i);
}
