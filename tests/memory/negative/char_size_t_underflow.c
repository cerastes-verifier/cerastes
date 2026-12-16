// expect: error overflow @ L13
// mode: c23, c++20
// twin: tests/memory/char_size_t_range.c
// Pins: 0022: without 0 < i the unsigned subtraction i - 1 may wrap below zero: checked, not modular
// Pre-registered from record 0075 item 1 (Part A), before any run: overflow at the marked line
#include <cerastes.h>
#include <stddef.h>
int prev_s(const signed char *p, size_t n, size_t i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100 && i <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
  (void)n;
  int v = p[i - 1];  // <- here
  return v - v;
}
