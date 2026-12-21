// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): e3_readsload.c: a post-state load through a place the function cannot write (a `reads` atom, not `owns`) is an INPUT: `r == 1 || *pp == q` compares two inputs (a STRONG occurrence), refused. Only an unguarded `owns` atom makes a load an output
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

int same(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && (r == 1 || *pp == q));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *c = &y[0];
  int s = same(&c, &x[1]);
  if (s == 0) {
    return 1;
  }
  return 0;
}
