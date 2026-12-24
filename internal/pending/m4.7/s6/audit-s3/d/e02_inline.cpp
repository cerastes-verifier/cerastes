#include <cerastes.h>
struct E {};
struct one { [[no_unique_address]] E e; int k; };
one *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
one *where() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static one s; return &s; }
void use() { (void)get(); (void)where(); }
