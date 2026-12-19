// expect: error overflow @ L19
// mode: c23, c++20
// twin: tests/memory/main_args_pass_reads_range.c
// Pins: 0075 item 17 (advisor's pin reads_range(argv, argc + 1)): the count argc + 1 overflows when argc is INT_MAX (program_start bounds argc below only): overflow at the argument, the range itself is inside the share; home M8 if a bound on argc is wanted
// Pre-registered from record 0075 item 17 (Part M), before any run: overflow at the marked line
#include <cerastes.h>
#include <stddef.h>

int pass(char **argv, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(argv, n))
    CERASTES_ENSURES(r, cerastes_reads_range(argv, n) && r == n)
{
  (void)argv;
  return n;
}

int main(int argc, char **argv)
{
  int n = pass(argv, argc + 1);  // <- here
  return n;
}
