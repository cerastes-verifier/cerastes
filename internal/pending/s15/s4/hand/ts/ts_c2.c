// T-S (c): literal root: a pointer local tied to a literal stands for the tied result
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

const char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

size_t on_literal(char c)
{
    const char *p = find("xyz", c);
    const char *q = "xyz";
    if (p == NULL)
    {
        return 0;
    }
    return strlen(q);
}
