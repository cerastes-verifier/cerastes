// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L31
// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L46
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: 1552 (a): the forms of const_mem_arr_reject_bodyless.c as contract types, whose trusted entry is held by nothing that checks it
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

static struct item g[2] = {{1, 2}, {3, 4}};
static struct shelf gs = {{{1, 2}, {3, 4}}, 0};

typedef void t_range(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))  // <- here
    CERASTES_ENSURES(cerastes_owns_range(p, 2));
typedef void t_elem(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))  // <- here
    CERASTES_ENSURES(cerastes_owns(p[0]));
typedef void t_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))  // <- here
    CERASTES_ENSURES(cerastes_owns(g));
typedef void t_gs(void)
    CERASTES_REQUIRES(cerastes_owns(gs))  // <- here
    CERASTES_ENSURES(cerastes_owns(gs));
typedef void t_gs_stock(void)
    CERASTES_REQUIRES(cerastes_owns(gs.stock))  // <- here
    CERASTES_ENSURES(cerastes_owns(gs.stock));
typedef void t_whole(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))  // <- here
    CERASTES_ENSURES(cerastes_owns(*s));
typedef void t_member(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))  // <- here
    CERASTES_ENSURES(cerastes_owns(s->stock));

void use(t_range *a, t_elem *b, t_global *c, t_gs *d, t_gs_stock *e, t_whole *f, t_member *h)
    CERASTES_REQUIRES(a != NULL && b != NULL && c != NULL && d != NULL && e != NULL && f != NULL && h != NULL)
{
  (void)a;
  (void)b;
  (void)c;
  (void)d;
  (void)e;
  (void)f;
  (void)h;
  if (g[0].count == 0 || gs.n == 0) { return; }
}
