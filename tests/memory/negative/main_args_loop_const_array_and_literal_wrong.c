// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/main_args_loop_const_array_and_literal.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): an off-by-one check after the loop (count == argc - 1; the invariant proves count == argc), in the shape of its positive twin: the check fails at its line, one error
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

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
  CERASTES_CHECK(count == argc - 1);  // <- here
  return K[1] != 2 || name[0] != 'p' || count != argc;
}
