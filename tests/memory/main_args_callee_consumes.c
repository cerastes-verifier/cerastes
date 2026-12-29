// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6 (record 0081; question 1916): `take` takes a read share of argv[0 .. n] and does not return it, so main holds less of argv than it held at entry; the loop over argv[i] holds each slot at the least share it has
// Was tests/memory/negative/main_args_callee_consumes.c (M4.5e1f session 2's approved flip)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

int take(char **v, int n)
    CERASTES_REQUIRES(0 <= n && n < 1000 && cerastes_reads_range(v, n + 1))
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
