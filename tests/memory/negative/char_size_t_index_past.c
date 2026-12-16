// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/char_size_t_range.c
// Pins: 0060 item 10: p[n] with n the size_t count is one past the range: the bound row and the read permission each fail at the read
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int past(const char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return p[n];  // <- here
}
