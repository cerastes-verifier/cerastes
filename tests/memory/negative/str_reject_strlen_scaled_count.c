// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_range_count.c
// Pins: 0075 item 4 (refused, tag string): a range's count is cerastes_strlen alone or with a constant or parameter added or subtracted: twice it is refused
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t, 2 * cerastes_strlen(s)))  // <- here
{
  (void)s;
  (void)t;
  return 0;
}
