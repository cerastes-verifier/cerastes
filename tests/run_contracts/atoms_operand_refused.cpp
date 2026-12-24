// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-string @ L46
// expect: rejected cerastes-string @ L54
// expect: rejected cerastes-unsupported_annotation @ L62
// expect: rejected cerastes-unsupported_annotation @ L70
// run-contracts: ok
// atoms_operand.cpp for the range, string and vlibc atoms, which `cerastes verify` refuses here: under the opt-in they too look
// at the mark first.
#include <cerastes.h>

struct leaf {
    int v;
    int cells[2];
    char text[4];
};

struct mid {
    leaf* l;
};

struct top {
    mid* m;
    int n;
};

void c_owns_range(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns_range(t->m->l->cells, 2) : true)
{
    (void)t;
}

void c_reads_range(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_reads_range(t->m->l->cells, 2) : true)
{
    (void)t;
}

void c_string(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_string(t->m->l->text) : true)
{
    (void)t;
}

void c_owns_string(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns_string(t->m->l->text) : true)
{
    (void)t;
}

void c_owns_vlibc_block(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_owns_vlibc_block(t->m->l) : true)
{
    (void)t;
}

void c_zeroed(top* const t)
    CERASTES_REQUIRES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_owns(*t) && t->n == 0 && t->m == nullptr)
    CERASTES_ENSURES(cerastes_old(t->n) > 0 ? cerastes_zeroed(t->m->l, sizeof(leaf)) : true)
{
    (void)t;
}

int main()
{
    top t = {nullptr, 0};
    c_owns_range(&t);
    c_reads_range(&t);
    c_string(&t);
    c_owns_string(&t);
    c_owns_vlibc_block(&t);
    c_zeroed(&t);
    return 0;
}
