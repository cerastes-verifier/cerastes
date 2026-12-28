// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0078 item 12: `cerastes_strlen(r)` of a result as a range's count in the same `ensures` is refused (the count rule of record 0060 item 3; no second `cerastes-string` line since Audit S's text fix)
// Audit S's program y04; measured on the built code before this file was written
#include <cerastes.h>
#include <stddef.h>

const char *tail(const char *s, char *d)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(d, 4))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_owns_range(d, cerastes_strlen(r)))  // <- here
{
  (void)d;
  return s;
}
