// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the refusals of the directive are rejected tests (negative/source_include_next_*.c)
// Pins: record 0011, amendment of 2026-12-28, (1): a text that only looks like the directive (in a comment, a block comment, a string literal) is none.
// Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
#include <cerastes.h>
// #include_next <limits.h>
/*
#include_next <limits.h>
*/

int f(void)
    CERASTES_ENSURES(r, r == 14)
{
  return (int)sizeof("#include_next ") - 1;
}
