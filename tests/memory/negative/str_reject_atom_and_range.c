// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (refused, tag string): one atom per parameter and no other atom on it: cerastes_string(s) with cerastes_reads_range(s, 2)
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(s, 2))  // <- here
{
  (void)s;
  return 0;
}
