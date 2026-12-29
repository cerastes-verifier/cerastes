// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_annotation @ L41
// expect: rejected cerastes-unsupported_annotation @ L44
// expect: rejected cerastes-unsupported_annotation @ L47
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: 1552 (a): a function without a body: `owns_range`, an element `owns`, the whole-array `owns` of a global, a whole-object `owns` over a global structure that holds such an array, of its member array, over a parameter's structure and of its member array
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run; the lines of the calls were added after the first run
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

// Another unit defines them.
void f_range(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))  // <- here
    CERASTES_ENSURES(cerastes_owns_range(p, 2));
void f_elem(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))  // <- here
    CERASTES_ENSURES(cerastes_owns(p[0]));
void f_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))  // <- here
    CERASTES_ENSURES(cerastes_owns(g));
void f_gs(void)
    CERASTES_REQUIRES(cerastes_owns(gs))  // <- here
    CERASTES_ENSURES(cerastes_owns(gs));
void f_gs_stock(void)
    CERASTES_REQUIRES(cerastes_owns(gs.stock))  // <- here
    CERASTES_ENSURES(cerastes_owns(gs.stock));
void f_whole(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))  // <- here
    CERASTES_ENSURES(cerastes_owns(*s));
void f_member(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))  // <- here
    CERASTES_ENSURES(cerastes_owns(s->stock));

// A declaration that nothing calls and that has no structure pointer parameter is never read.
void use(void)
{
  f_global();
  f_gs();
  f_gs_stock();
  if (g[0].count == 0 || gs.n == 0) { return; }
}
