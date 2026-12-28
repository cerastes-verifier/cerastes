// T-S (e),(f): a store into the buffer between the call and strlen
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

char *find(char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))));

void zero_before(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) >= 4)
{
    char *p = find(s, c);
    if (p != NULL && s + 2 <= p)
    {
        s[1] = 0;
        size_t n = strlen(s);
    }
}

void zero_after(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) >= 4)
{
    char *p = find(s, c);
    if (p != NULL && p <= s + 1)
    {
        s[3] = 0;
        size_t n = strlen(s);
    }
}

void clobber_nul(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) >= 4)
{
    char *p = find(s, c);
    if (p != NULL)
    {
        size_t n0 = strlen(s + 0);
        s[n0] = 'a';
        size_t n = strlen(s);
    }
}

void zero_at_p(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) >= 4)
{
    char *p = find(s, c);
    if (p != NULL && p < s + 3)
    {
        *p = 0;
        size_t n = strlen(s);
    }
}

void array_store(char c)
{
    char buf[8] = "abcabc";
    char *p = find(buf, c);
    if (p != NULL)
    {
        buf[1] = 0;
        size_t n = strlen(buf + 0);
    }
}
