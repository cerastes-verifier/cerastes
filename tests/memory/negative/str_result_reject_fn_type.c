// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0078 item 12: the contract of a function-pointer type states no atom on a result
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the type's `ensures`; UNSURE: the line
#include <cerastes.h>
#include <stddef.h>

typedef char *find_fn(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))));  // <- here

void f(find_fn *g, const char *s)
    CERASTES_REQUIRES(g != NULL && cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  g(s, 'a');
}
