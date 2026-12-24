#include <cerastes.h>
struct pair { int a; int b; };
pair *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
struct w { int z; pair *where() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static pair s; return &s; } };
template <class T> T *twhere() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static T s; return &s; }
void use() { (void)get(); (void)twhere<pair>(); }
