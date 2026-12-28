#include "cerastes.h"
#include <stdlib.h>
struct item { const int id; int count; const char tag[4]; };
typedef void del(struct item *p) CERASTES_REQUIRES(cerastes_owns_block(p));
static void d1(struct item *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { free(p); }
static void go(del *f, struct item *p) CERASTES_REQUIRES(f != NULL && cerastes_owns_block(p)) { f(p); }
int main(void) {
  struct item *p = malloc(sizeof *p);
  if (p == NULL) { return 0; }
  go(d1, p);
  return 0;
}
