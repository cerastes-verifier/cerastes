// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/main_args_loop_literal_free_after.c
// Pins: 0075 item 9 ("Amended in session 7") and question 657 (S7 test-mutator-l1): a heap cell allocated before the loop is freed in the loop body (and once more after it, so that the only error is the loop's): the iteration ends without the permission to `*h` that it began with; the literal in main and argv's share do not hide it
// Pre-registered from record 0075 item 9 (Amended in session 7) and the probes of il-analyst-l1 (report 2), before any run: permission at the marked line (the loop's closing brace)
// Correction after the first run (question 160): the first run reported permission at the loop's closing brace (`an iteration of this loop ends without the permission to *h that it began with`, the free consumed the cell the loop carries) and a second error, `leak` at main's return (the cell is freed only in the loop), not invalid-free at the free: the program now also frees h after the loop (so the leak is gone), and the expectation is permission at the brace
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
    free(h);
    i++;
  }  // <- here
  free(h);
  return name[0] != 'p' || argv == NULL;
}
