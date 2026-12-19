// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/main_args_loop_literal.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1), vacuity: after the loop and its check a CERASTES_CHECK(false) must fail, so the held literal beside argv does not make the program's state unsatisfiable (the loop's snapshots subtract the group from the liveness place)
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  const char *name = "prog";
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc);
  CERASTES_CHECK(false);  // <- here
  return name[0] != 'p';
}
