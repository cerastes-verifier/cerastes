// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (S7 test-mutator-m3): a single heap `char *` cell, written and freed by the entry with arguments: `free(pp)` owns all of the cell, so the invalid-free row `perm(pp.v_ptr_schar) != write` passes; the twin that first lends a read share to `peek` and does not get it back is negative/main_args_free_after_read_share.c
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  char **pp = (char **)malloc(sizeof(char *));
  (void)argc;
  (void)argv;
  if (pp == NULL) {
    return 2;
  }
  *pp = NULL;
  free(pp);
  return 0;
}
