// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (Audit M's x3_keep probe, S7 test-mutator-m3): a callee that takes a read share of argv[0 .. n] and returns it (`ensures reads_range(v, n + 1)`) leaves main its whole share, so the loop over argv[i] that follows begins holding argv[0 .. argc] at the entry's amount; the callee that does not return the share is main_args_callee_consumes.c (verified since M4.5e1f), and the must-fail twin is negative/main_args_callee_keeps_end.c
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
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
  return r;
}
