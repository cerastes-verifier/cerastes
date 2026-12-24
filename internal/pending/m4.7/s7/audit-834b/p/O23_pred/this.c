#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
struct N { int v; struct N *n; };
[[cerastes::predicate]] bool nodes(struct N *p) { return p == NULL || (cerastes_owns(*p) && nodes(p->n)); }
int main(void) { return 0; }
