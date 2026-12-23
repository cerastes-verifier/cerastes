#include <cerastes.h>
CERASTES_PURE int plen(CERASTES_OWNING cerastes_seq(int) s);
void f(CERASTES_OWNING cerastes_seq(int) s);
void f(cerastes_seq(int) s) { (void)s; }
