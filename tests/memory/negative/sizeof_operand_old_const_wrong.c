// expect: error postcondition @ L13
// expect: error postcondition @ L24
// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/sizeof_operand_old_const.c
// Pins: record 0084 C7: the old value of a `const` place keeps its meaning; a claim of another value is reported
#include <cerastes.h>

int of_old_over_a_const_place(const int a[3])
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, r == cerastes_old(*a) && cerastes_reads(*a))
{
  return 0;  // <- here
}

struct row {
  int v;
};

int of_old_over_a_member_of_a_const_structure(const struct row* p)
    CERASTES_REQUIRES(cerastes_reads(p->v))
    CERASTES_ENSURES(r, r == cerastes_old(p->v) && cerastes_reads(p->v))
{
  return 0;  // <- here
}

int of_old_over_an_element(const int a[3])
    CERASTES_REQUIRES(cerastes_reads_range(a, 3))
    CERASTES_ENSURES(r, r == cerastes_old(a[2]) && cerastes_reads_range(a, 3))
{
  return 0;  // <- here
}
