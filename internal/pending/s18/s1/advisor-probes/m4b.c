#include "m4.h"
struct s { int a; };
void g(struct wrap *w) CERASTES_REQUIRES(pw(w)) { f(w); }
