// T-S (c): the argument for s is a local array, a literal, a read-only const array
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

const char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

static const char K[4] = "abc";

size_t on_array(char c)
{
    char buf[8] = "abcabc";
    const char *p = find(buf, c);
    if (p == NULL)
    {
        return 0;
    }
    return strlen(buf + 0);
}

size_t on_literal(char c)
{
    const char *p = find("xyz", c);
    if (p == NULL)
    {
        return 0;
    }
    return strlen("xyz");
}

size_t on_table(char c)
{
    const char *p = find(K, c);
    if (p == NULL)
    {
        return 0;
    }
    return strlen(K);
}
