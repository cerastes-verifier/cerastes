// proposed pin: kills c-owns-operand-first (SIGSEGV): the operand of an atom reads through a null pointer on the arm the state does not take
#include <cerastes.h>
struct leaf { int v; };
struct mid { leaf* l; };
struct top { mid* m; int n; };
int f(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->m == nullptr && t->n == 0)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns(t->m->l->v) : true)
{ (void)t; return 0; }
int main() { top t = {nullptr, 0}; return f(&t); }
