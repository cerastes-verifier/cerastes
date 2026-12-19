// expect: error invalid-free @ L26
// mode: c23, c++20
// twin: tests/memory/main_args_free_heap_cell.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the permission row of `free` on a single `char *` cell (the row `perm(p.v_ptr_schar) != write` that `free(argv)` also prints): `peek` takes a read share of the heap cell `*pp` and does not return it, so main holds only part of it and `free(pp)` fails (invalid-free: it does not own all of it); the same program without `peek` verifies
// Pre-registered from record 0075 item 17 (Part M), before any run: invalid-free at the marked line
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

void peek(char **v)
    CERASTES_REQUIRES(cerastes_reads_range(v, 1))
{
  (void)v;
}

int main(int argc, char **argv)
{
  char **pp = (char **)malloc(sizeof(char *));
  (void)argc;
  (void)argv;
  if (pp == NULL) {
    return 2;
  }
  *pp = NULL;
  peek(pp);
  free(pp);  // <- here
  return 0;
}
