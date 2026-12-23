#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int small_fn(int x) CERASTES_REQUIRES(x < 10);
static int inc(int x) { return x < 100 ? x + 1 : x; }
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static int small(int x) CERASTES_REQUIRES(x < 10) { return x; }
struct two { pos_fn *p[2]; small_fn *s[2]; };
struct tab { unop t[2]; };
static unop const ct[3] = {inc, NULL, inc};

int w_k_cell(void)
{
  struct two a[2] = {{{one, zero}, {small, zero}}}; /* L16: zero is no pos_fn */
  return 0;
}
int w_call_pre(void)
{
  struct two a[2] = {{{one, one}, {small, small}}};
  return a[0].s[0](20); /* L22: precondition of small_fn */
}
int w_post(void)
{
  struct two a[2] = {{{one, one}, {small, small}}};
  int r = a[0].p[1](3);
  CERASTES_CHECK(r > 1); /* L28: only r > 0 is known */
  return r;
}
int w_hole(void)
{
  struct two a[2] = {{{one, one}, {small, small}}};
  return a[1].p[0](1); /* L34: the rest is null */
}
int w_null(void)
{
  struct two a[2] = {{{one, NULL}, {small, small}}};
  return a[0].p[1](1); /* L39: null */
}
int w_folded_null(void)
{
  struct tab a[2] = {{{ct[0], ct[1]}}, {{ct[2], ct[0]}}};
  CERASTES_CHECK(a[0].t[0] == inc && a[1].t[0] == inc && a[1].t[1] == inc);
  return a[0].t[1](1); /* L45: ct[1] is null */
}
int w_value(void)
{
  struct tab a[2] = {{{inc, NULL}}, {{NULL, inc}}};
  CERASTES_CHECK(a[1].t[0] == inc); /* L50: false */
  return 0;
}
int w_cross(void)
{
  struct two a[2] = {{{one, one}, {small, small}}, {{one, NULL}, {NULL, small}}};
  CERASTES_CHECK(a[1].s[0] != NULL); /* L56: false */
  return 0;
}
int ok_all(void)
{
  struct two a[2] = {{{one, one}, {small, small}}, {{one, NULL}, {NULL, small}}};
  CERASTES_CHECK(a[1].p[1] == NULL && a[1].s[0] == NULL && a[0].p[0] == one);
  int r = a[1].p[0](5);
  CERASTES_CHECK(r > 0);
  return a[1].s[1](9) + r;
}
