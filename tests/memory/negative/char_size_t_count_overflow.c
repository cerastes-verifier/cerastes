// expect: error overflow @ L9
// mode: c23, c++20
// twin: tests/memory/char_size_t_range.c
// Pins: 0060 item 3 and 0022: without n <= 100 the count n + 1 of a size_t n may wrap past SIZE_MAX: the contract's well-formedness row fails at the requires (unsigned arithmetic is checked)
// Pre-registered from record 0075 item 1 (Part A), before any run: overflow at the marked line
#include <cerastes.h>
#include <stddef.h>
int second_u(const unsigned char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n + 1))  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  return p[n] - p[n];
}
