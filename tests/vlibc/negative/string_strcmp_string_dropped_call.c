// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_strcmp_string.c
// Pins: 0075 item 14: string_strcmp_string.c with the call to `strcmp` dropped (`return 0;`): the result 0 does not make the lengths equal, so the postcondition fails at the return (a mutant of the positive without the call, so the one that Silicon checks quickly; the postcondition twin string_strcmp_string_wrong.c is in tests/long/)
// Pre-registered from record 0075 item 14 and M4.6 session 8 (answer 3(a): string_strcmp_string_wrong.c moved to tests/long/, so the positive needs an error twin outside it, decision 0057 item 6; string_strcmp_string_weak_pre.c took 81 s for both modes, as long as the moved test), before any run: postcondition at the return
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return 0;  // <- here
}
