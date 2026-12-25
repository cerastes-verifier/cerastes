#include <cerastes.h>
#include <stddef.h>
typedef int cb_fn(int);
static inline int inc(int x) { return x < 100 ? x + 1 : x; }
struct s { cb_fn *cb; };
typedef void setter_fn(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->cb == inc);
setter_fn *get_setter(void)
    CERASTES_ENSURES(r, r != NULL);
