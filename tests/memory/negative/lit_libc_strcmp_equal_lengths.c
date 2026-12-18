// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/lit_libc_strcmp.c
// Pins: two literals of the same length: the contract only says r != 0 || lengths equal, which holds for equal lengths with r == 0, so r != 0 is not provable
// Pre-registered from record 0075 items 6 (i), 10 and 14 (Part C1), before any run: postcondition at the marked line
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int same_length(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings("abc", "abd");  // <- here
}
