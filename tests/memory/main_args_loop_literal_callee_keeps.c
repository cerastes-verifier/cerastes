// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): each iteration lends argv[0 .. argc] to `take`, which returns the share (`ensures reads_range`): the iteration ends holding the share it began with; the twin whose callee does not return it is negative/main_args_loop_literal_callee_consumes.c
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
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
  const char *name = "prog";
  if (argc >= 1000) {
    return 2;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && argc < 1000)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    take(argv, argc);
    i++;
  }
  return name[0] != 'p';
}
