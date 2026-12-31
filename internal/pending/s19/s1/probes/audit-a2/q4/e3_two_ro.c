#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
static const int LK[2] = {1, 2};
/* two statics, one object consumed twice over, one taken from a parameter and one from a result */
struct obj { int v; };
struct obj* obj_new(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void obj_delete(struct obj* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);
void join(struct obj* a, struct obj* b) CERASTES_REQUIRES(cerastes_owns(*a)) CERASTES_REQUIRES(cerastes_owns(*b)) CERASTES_ENSURES(true);
void use(void) {
  int lc = LK[0]; (void)lc;
 struct obj* r = obj_new(); struct obj* t = obj_new(); obj_delete(r); obj_delete(t); }
