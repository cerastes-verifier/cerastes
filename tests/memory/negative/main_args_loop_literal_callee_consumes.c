// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/main_args_loop_literal_callee_keeps.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), the back-edge rows of the held share: `take` keeps half of the share it is lent (no ensures), so each iteration ends with less of argv[0 .. argc] than it began with: one permission error at the loop, with a literal in main beside argv
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: permission at the marked line (the loop's closing brace)
// Correction after the first run (question 160): the first run reported the back-edge permission error at the closing brace of the loop body, not at the `while` line: expect line and marker moved to the brace; the verdict (permission, one error) is as pre-registered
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
  }  // <- here
  return name[0] != 'p';
}
