// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): the same heap cell freed once after the loop over argv, beside a literal in main: verifies; the twin that frees in the loop is negative/main_args_loop_literal_free_heap.c
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  const char *name = "prog";
  char *h = (char *)malloc(1);
  if (h == NULL) {
    return 2;
  }
  *h = 'a';
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    i++;
  }
  free(h);
  return name[0] != 'p' || argv == NULL;
}
