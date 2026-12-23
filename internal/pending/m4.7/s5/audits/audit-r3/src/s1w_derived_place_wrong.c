// probe s1w_derived_place_wrong.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
struct tab { unop *t; };
static int rds(struct tab *s)
    CERASTES_REQUIRES(cerastes_reads(s) && cerastes_reads_range(s->t, 2))
    CERASTES_ENSURES(cerastes_reads(s) && cerastes_reads_range(s->t, 2))
{
  return s->t[0] != NULL;
}
int main(void)
{
  unop a[2] = {inc, dec};
  struct tab s = { a };
  int r = (rds(&s) == 1) == (rds(&s) == 2);
  CERASTES_CHECK(a[1] == inc); // WRONG
  return r;
}
