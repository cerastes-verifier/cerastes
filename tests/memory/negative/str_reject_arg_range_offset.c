// expect: rejected cerastes-string @ L17
// mode: c23, c++20
// twin: tests/memory/str_call_range_reads.c
// Pins: 0075 item 6 (iii) (C5, tag string, home M8): a range parameter whose range atom starts at an offset (`cerastes_reads_range(p + 1, n)`): passed as p itself it is not the root
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(const char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n))
{
  (void)n;
  return my_strlen(p);  // <- here
}
