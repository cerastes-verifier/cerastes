// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/const_array_libc_strcmp.c
// Pins: two const arrays of equal length: the contract only says r != 0 or equal lengths, which holds with r == 0, so r != 0 is not provable: the postcondition fails at the return
// Pre-registered from record 0075 items 6 (iii), 11 (c) and 14 (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char A[] = "abc";
static const char B[] = "xyz";

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int same_length(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings(A, B);  // <- here
}
