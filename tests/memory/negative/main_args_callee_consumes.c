// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/main_args_callee_keeps.c
// Pins: 0075 item 17 (Audit M's x3_keep probe, S7 test-mutator-m3), the loop-entry permission row of the entry's synthetic range: `take` takes a read share of argv[0 .. n] and does not return it (no `ensures reads_range`), so main holds only part of its entry share after the call and the loop over argv[i] "begins without the permission to every element of argv[0..argc + 1)": one permission error at the loop, the shape of array_loop_entry_keep.c for the entry's own range
// Pre-registered from the probe `x3_keep.c` of Audit M (its second error, in `take`'s own body, is gone here: `take` returns n): permission at the marked line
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
  while (i < argc) {  // <- here
    if (argv[i] != NULL) {
      r = 1;
    }
    i++;
  }
  return r;
}
