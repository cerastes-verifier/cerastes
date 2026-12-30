#include <cerastes.h>
#include <stddef.h>
struct obj { int v; };
struct obj* obj_new(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void obj_delete(struct obj* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);
void use(void) { struct obj* r = obj_new(); struct obj* t = obj_new(); obj_delete(r); obj_delete(r); }
