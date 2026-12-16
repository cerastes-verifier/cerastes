// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_range_count.c
// Pins: 0075 item 4 (T5, narrowed by the orchestrator's decision in part-b-build.md; tag string, home M8): cerastes_strlen as a range atom's offset is the one position of the term that stays refused
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t + cerastes_strlen(s), 1))  // <- here
{
  (void)s;
  (void)t;
  return 0;
}
