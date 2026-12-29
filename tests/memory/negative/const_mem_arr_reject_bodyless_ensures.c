// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: 1552 (a): the atom licenses no read of the leaf in the `ensures`, even where the clause restates it: for a range and for a member array
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

// Another unit defines them.
void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))  // <- here
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[0].id == cerastes_old(p[0].id));
void g(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))  // <- here
    CERASTES_ENSURES(cerastes_owns(s->stock) && s->stock[0].id == cerastes_old(s->stock[0].id));
