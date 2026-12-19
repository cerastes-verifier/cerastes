// expect: error lifetime @ L14
// mode: c23, c++20
// twin: tests/memory/main_args_pass_reads_range.c
// Pins: 0075 item 17 (advisor's pin: argv passed to a helper that loads argv[i]; home M8): the helper holds reads_range(argv, n) but nothing says the pointer it loads points into an argument block (ARGV_LIVE is not in any contract): the use row of the loaded pointer fails, `lifetime` in the helper
// Pre-registered from record 0075 item 17 (Part M), before any run: lifetime at the marked line (in the helper; main's call is fine). RE-REGISTERED before any run (audit M0 should-fix 6, m0-decisions 8): first written `permission`; the code's category for the use row of a loaded pointer is `lifetime` (the base printed `L14 lifetime` for this very helper, edg-backend-m report 1)
#include <cerastes.h>
#include <stddef.h>

int has_first(char **argv, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(argv, n))
    CERASTES_ENSURES(r, cerastes_reads_range(argv, n))
{
  (void)n;
  char *a = argv[0];  // <- here
  return a != NULL;
}

int main(int argc, char **argv)
{
  if (argc > 0) {
    return has_first(argv, argc);
  }
  return 0;
}
