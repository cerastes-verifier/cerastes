// expect: error permission @ L18
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_reads_range_arg.c
// Pins: a literal as the argument of an owned range (cerastes_owns_range): the program holds only write / (L + 1) of each literal cell, so the callee's write permission is not there (C only: a literal converts to char * in C, not in C++)
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: permission at the marked line (the call)
#include <cerastes.h>
#include <stddef.h>
void put(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 'x';
}

void use(void)
{
  put("abc", 4);  // <- here
}
