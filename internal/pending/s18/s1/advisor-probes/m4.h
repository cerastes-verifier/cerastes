#include <cerastes.h>
struct s;
struct wrap { struct s *in; };
CERASTES_PREDICATE bool pw(struct wrap *w) { return cerastes_owns_block(w) && cerastes_owns_block(w->in); }
void f(struct wrap *w) CERASTES_REQUIRES(pw(w));
