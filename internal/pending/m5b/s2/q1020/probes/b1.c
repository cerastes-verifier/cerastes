#include <cerastes.h>
#include <stdlib.h>
struct s { int v; };
#define ID(...) __VA_ARGS__
#define PICK(a, b, n, ...) n
#define COUNT(...) PICK(__VA_ARGS__, 2, 1, 0)
CERASTES_PREDICATE bool P(struct s *p) { return cerastes_owns_block(p); }
CERASTES_PURE int g(struct s *p) CERASTES_REQUIRES(P(p)) CERASTES_ENSURES(r, r == 2)
{
    return ID(COUNT cerastes_unfolding(P(p), p->v));
}
int main(void) { return 0; }
