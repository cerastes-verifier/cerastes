#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { int a; };
typedef void sink_fn(struct s *p) CERASTES_REQUIRES(cerastes_owns_block(p));
void drop(struct s *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { free(p); }
void keep(struct s *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { (void)p; } /* BAD leak */
void call(sink_fn *f, struct s *p) CERASTES_REQUIRES(f != NULL && cerastes_owns_block(p)) { f(p); }
int main(void) { struct s *p = (struct s *)malloc(sizeof *p); if (p == NULL) { return 1; } p->a = 1; call(drop, p); return 0; }
