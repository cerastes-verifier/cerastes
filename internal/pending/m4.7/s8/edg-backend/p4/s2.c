#include <cerastes.h>
#include <stddef.h>
typedef void H(int);
typedef void K1(void);
K1 *get_hook(void) CERASTES_ENSURES(r, r != NULL);
static void f(int n)
{
  static int c;
  c = 1;
  K1 *p = get_hook();
  if (p != NULL) {
    p();
  }
  CERASTES_CHECK(c == 1);
  (void)n;
}
struct s { H *cb; };
CERASTES_PREDICATE bool is_f(struct s *h) { return cerastes_owns_block(h) && h->cb == NULL; }
void use(struct s *h) CERASTES_REQUIRES(is_f(h)) CERASTES_ENSURES(is_f(h)) {}
int main(void) { f(1); return 0; }
