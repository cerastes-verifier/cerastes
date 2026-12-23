// probe v1_values
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
static unop const other[2] = {dec, inc};
static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[i] != NULL) { return t[i](x); }
  return x;
}
static int two(unop const *a, unop const *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  return a[0] != NULL && b[1] != NULL;
}
int ext(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));

static int v1_rcv_wrong(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  CERASTES_CHECK(t[0] == inc); // WRONG
  return 0;
}
static int v1_rcv_call_wrong(unop const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0](x); // WRONG
}
static int v1_rcv_nn(unop const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && t[1] != NULL)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[1](x);
}
static int v1_call_nn_right(int x)
{
  return v1_rcv_nn(table, x);
}
static int v1_call_nn_wrong(int x)
{
  unop const h[2] = {inc, NULL};
  return v1_rcv_nn(h, x); // WRONG
}
static int v1_local_const_null_wrong(int x)
{
  unop const h[2] = {inc, NULL};
  unop const *p = h;
  return p[1](x); // WRONG
}
static int v1_local_kc(int x)
{
  unop const h[2] = {inc, NULL};
  unop const *const p = h;
  CERASTES_CHECK(p[0] == inc);
  return p[0](x);
}
static int v1_mut_after_wrong(void)
{
  unop m[2] = {inc, dec};
  unop const *p = m;
  m[0] = dec;
  CERASTES_CHECK(p[0] == inc); // WRONG
  return 0;
}
static int v1_mut_after_right(void)
{
  unop m[2] = {inc, dec};
  unop const *p = m;
  m[0] = dec;
  CERASTES_CHECK(p[0] == dec);
  return 0;
}
static void poke(unop *w)
    CERASTES_REQUIRES(cerastes_owns_range(w, 2))
    CERASTES_ENSURES(cerastes_owns_range(w, 2))
{
  w[0] = NULL;
}
static int v1_mut_poked_wrong(int x)
{
  unop m[2] = {inc, dec};
  unop const *p = m;
  if (p[0] == NULL) { return 0; }
  poke(m);
  return p[0](x); // WRONG
}
static int v1_both_wrong(unop const *t, unop *w, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_owns_range(w, 2) && t[0] != NULL)
    CERASTES_ENSURES(cerastes_reads_range(t, 2) && cerastes_owns_range(w, 2))
{
  w[0] = NULL;
  return t[0](x);
}
static int v1_both_call_wrong(int x)
{
  unop m[2] = {inc, dec};
  return v1_both_wrong(m, m, x); // WRONG
}
int main(void)
{
  return v1_rcv_wrong(table) + v1_rcv_call_wrong(table, 1) + v1_call_nn_right(1) + v1_call_nn_wrong(1) + v1_local_const_null_wrong(1) + v1_local_kc(1) +
         v1_mut_after_wrong() + v1_mut_after_right() + v1_mut_poked_wrong(1) + v1_both_call_wrong(1);
}
