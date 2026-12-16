// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/char_reads_range.c
// Pins: 0060 item 10 (tests/memory/negative/range_index_bound_high.c): p[n] is one past the range: its bound row and its read permission each fail at the read (two real cases at one line)
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int past(const signed char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return p[n];  // <- here
}
