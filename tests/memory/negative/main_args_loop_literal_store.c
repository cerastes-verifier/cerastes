// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/main_args_loop_literal.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): a store to argv[i] in the loop (the entry's share is a read share) beside a literal: the store's permission row fails at the store, a different field from the literal's cells (argv's cells are `char *`, the literal's `char`), so the one user error
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  const char *name = "prog";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    argv[i] = NULL;  // <- here
    i++;
  }
  return name[0] != 'p';
}
