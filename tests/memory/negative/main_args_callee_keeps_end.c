// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/main_args_callee_keeps.c
// Pins: the twin of main_args_callee_keeps.c (which the flip of main_args_callee_consumes.c left without one): a false check behind the loop (`argv[argc]` is the null pointer)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

int take(char **v, int n)
    CERASTES_REQUIRES(0 <= n && n < 1000 && cerastes_reads_range(v, n + 1))
    CERASTES_ENSURES(r, cerastes_reads_range(v, n + 1))
{
  (void)v;
  return n;
}

int main(int argc, char **argv)
{
  int r = 0;
  if (argc < 1000) {
    r = take(argv, argc);
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      r = 1;
    }
    i++;
  }
  CERASTES_CHECK(argv[argc] != NULL); // <- here
  return r;
}
