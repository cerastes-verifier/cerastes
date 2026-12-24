#include <cerastes.h>
struct one { int k; };
one *get() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));
template <class T> T *twhere() CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r)) { static T s; return &s; }
void use() { one *r = get(); one *q = twhere<one>(); q->k = 3; r->k = 5; CERASTES_CHECK(q->k == 3); }
