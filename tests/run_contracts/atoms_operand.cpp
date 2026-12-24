// expect: verified
// expect: native-ok
// run-contracts: ok
// The C spelling of an atom looks at the mark before its operand (record 0008, "Amended by S17", item 5): behind an unknown,
// the arm that the program's state does not take reads through a null pointer.  The range and string atoms are in
// atoms_operand_refused.cpp.
#include <cerastes.h>

struct leaf {
    int v;
};

struct mid {
    leaf* l;
};

struct top {
    mid* m;
    int n;
};

void c_owns(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns(t->m->l->v) : true)
{
    (void)t;
}

void c_reads(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_reads(t->m->l->v) : true)
{
    (void)t;
}

void c_live(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_live(t->m->l) : true)
{
    (void)t;
}

void c_owns_block(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns_block(t->m->l) : true)
{
    (void)t;
}

int main()
{
    top t = {nullptr, 0};
    c_owns(&t);
    c_reads(&t);
    c_live(&t);
    c_owns_block(&t);
    return 0;
}
