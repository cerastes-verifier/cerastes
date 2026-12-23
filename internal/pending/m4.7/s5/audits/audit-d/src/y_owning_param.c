#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { int a; };
typedef void sink_fn(CERASTES_OWNING struct s *p);
void call(sink_fn *f, CERASTES_OWNING struct s *p) CERASTES_REQUIRES(f != NULL) { f(p); }
int main(void) { return 0; }
