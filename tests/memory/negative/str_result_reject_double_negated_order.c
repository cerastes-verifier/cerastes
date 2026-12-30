// expect: rejected cerastes-string @ L13
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0088 item 1c and record 0078 item 12: the orderings of a result's string are read with the meaning "both in one array" only when
// every step down to them is `&&`, `||` or an arm of `?:`. Under `!!` they have C's order, which says no array, so the chain that
// ties the result to the string is not there and the string on the result is refused
// Pre-registered before any run of the file (M4.8 session 1, test-mutator-H-2): rejected `string` at the `ensures`
#include <cerastes.h>
#include <stddef.h>

char* find(const char* s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (!!(s <= r) && !!(r <= s + cerastes_strlen(s)) && cerastes_string(r))))
{
    size_t i = 0;
    CERASTES_INVARIANT(i <= cerastes_strlen(s))
    CERASTES_DECREASES(cerastes_strlen(s) - i)
    while (s[i] != 0)
    {
        if (s[i] == c)
        {
            return (char*)(s + i);
        }
        i++;
    }
    return NULL;
}
