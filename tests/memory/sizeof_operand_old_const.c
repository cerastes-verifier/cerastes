// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C7 "In C, `__typeof__` keeps the qualifiers": not inside an annotation, where no object is made, so `cerastes_old(e)` over a `const` place (written with `__typeof__`) stays accepted, over a dereference, over a member, over an element of a range and through a macro of the program. The twin:
// negative/sizeof_operand_old_const_wrong.c
#include <cerastes.h>

int of_old_over_a_const_place(const int a[3])
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, r == cerastes_old(*a) && cerastes_reads(*a))
{
  return a[0];
}

struct row {
  int v;
};

int of_old_over_a_member_of_a_const_structure(const struct row* p)
    CERASTES_REQUIRES(cerastes_reads(p->v))
    CERASTES_ENSURES(r, r == cerastes_old(p->v) && cerastes_reads(p->v))
{
  return p->v;
}

int of_old_over_an_element(const int a[3])
    CERASTES_REQUIRES(cerastes_reads_range(a, 3))
    CERASTES_ENSURES(r, r == cerastes_old(a[2]) && cerastes_reads_range(a, 3))
{
  return a[2];
}

#define SAME_AS_BEFORE(e) \
  CERASTES_REQUIRES(cerastes_reads(e)) CERASTES_ENSURES(r, r == cerastes_old(e) && cerastes_reads(e))

int of_old_written_by_a_program_macro(const int* p)
    SAME_AS_BEFORE(*p)
{
  return *p;
}
