// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (Audit M should-fix 3; the disjunct's second site, `struct_ptr_uses`): argv[1] travels through a structure copy (`struct S y = x`), a global pointer, a heap cell and back, in the entry: every use row of the pointer, in a structure's leaf as in a scalar, carries `|| ARGV_LIVE(block_of(leaf))`, so the chain holds and `u == argv[1]` is proved; a `static` local of the entry is read and written beside it (the auditor's q3_j.c without its trailing check(false))
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (the auditor's probe q3_j.c: its first check held)
#include <cerastes.h>
#include <stdlib.h>

struct S {
  char *p;
  int k;
};

static char *saved;

int main(int argc, char **argv)
{
  static int calls;
  calls = calls + 1;
  if (argc < 2) {
    return 0;
  }
  struct S x;
  x.p = argv[1];
  x.k = argc;
  struct S y = x;
  saved = y.p;
  char *t = saved;
  char **cell = (char **)malloc(sizeof(char *));
  if (cell == NULL) {
    return 2;
  }
  *cell = t;
  char *u = *cell;
  free(cell);
  CERASTES_CHECK(u != NULL && u == argv[1] && calls == 1);
  return u != argv[1];
}
