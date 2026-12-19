// expect: error precondition @ L21
// mode: c23, c++20
// twin: tests/memory/main_args_pass_reads_range.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the quantified rows of a call that needs `owns_range(char **, n)` when every one of them holds: the local array `a` is wholly owned, so the permission rows of the call pass and only the callee's `n == 1` fails (precondition at the call): a row that widens its range or loses its guard would then fail, so the call's own rows are exercised (main_args_pass_owns_range.c fails all of them at once, merged into one permission)
// Pre-registered from record 0075 item 17 (Part M), before any run: precondition at the marked line
#include <cerastes.h>
#include <stddef.h>

void eat(char **v, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_owns_range(v, n))
{
  (void)v;
  (void)n;
}

int main(int argc, char **argv)
{
  char *a[2] = {NULL, NULL};
  (void)argc;
  (void)argv;
  eat(a, 2);  // <- here
  return 0;
}
