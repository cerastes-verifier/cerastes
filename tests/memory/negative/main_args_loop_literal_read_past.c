// expect: error out-of-bounds @ L19
// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/main_args_loop_literal.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), an off-by-one read: argv[i + 2] reaches argv[argc + 1] on the last iteration, past the entry's share argv[0 .. argc]: the index may be outside the block (out-of-bounds) and the cell is not held (permission), the two merged errors of one read as in main_args_end_read_past.c; the literal does not change them
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: out-of-bounds and permission at the marked line
// Correction after the first run (question 160): the first run added an `overflow` error at `count++` (count has no bound in the invariant): the counter is now a flag (`found = 1`); the expectation (out-of-bounds and permission at the read) is unchanged
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  const char *name = "prog";
  int found = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (i < 2147483645 && argv[i + 2] != NULL) {  // <- here
      found = 1;
    }
    i++;
  }
  return found != 0 || name[0] != 'p';
}
