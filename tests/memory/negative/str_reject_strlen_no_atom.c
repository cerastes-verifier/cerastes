// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (refused, tag string): cerastes_strlen of a parameter whose only atom is a range
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_strlen(p) <= n)  // <- here
{
  (void)p;
  return n;
}
