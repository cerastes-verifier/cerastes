// expect: error lifetime @ L24
// mode: c23, c++20
// twin: tests/memory/main_args_struct_reload.c
// Pins: 0075 item 17 (Audit M should-fix 3): the same structure copy with a heap pointer that was freed (x.p = p; free(p); struct S y = x): the use row of the structure's leaf carries the disjunct and still fails, `lifetime`: ARGV_LIVE is not provable of a freed block (the auditor's q3_e.c)
// Audit M should-fix 3: lifetime at the marked line, one error (the auditor's probe printed `lifetime: uses `x.p` after the object it points to may have ended`)
#include <cerastes.h>
#include <stdlib.h>

struct S {
  char *p;
  int k;
};

int main(int argc, char **argv)
{
  char *p = (char *)malloc(1);
  if (p == NULL) {
    return 2;
  }
  struct S x;
  x.p = p;
  x.k = argc;
  free(p);
  struct S y = x;  // <- here
  return y.k - argc + (argv[argc] != NULL);
}
