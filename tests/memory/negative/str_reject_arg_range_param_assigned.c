// expect: rejected cerastes-string @ L18
// mode: c23, c++20
// twin: tests/memory/str_call_range_reads.c
// Pins: 0075 item 6 (iii) (auditor-report-5, probe t6_g1.c): a range parameter that is assigned (p = b) before it is passed as a string no longer names the range its contract holds: refused at the call
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes (auditor-report-5), before any run on frozen/b2 (the probes are in audb2/p/): rejected cerastes-string at the call once the edg-backend's fix lands
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && p[3] == 0)
{
  char b[8] = "abcdefg";
  p = b;
  return my_strlen(p);  // <- here
}
