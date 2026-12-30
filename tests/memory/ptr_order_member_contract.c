// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1c: a negated ordering and the condition of ?: in a requires have C's order (members the wrong way round satisfy !(p < q), two unrelated objects do too); a positive ordering, also under ||, keeps saying 'one array'
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
struct S {
  int x;
  int y;
};

void not_below(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p < q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(p < q));
  (void)p;
  (void)q;
}

void chosen(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && ((p < q) ? n == 1 : n == 2))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

void one_array(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(q < p));
  (void)p;
  (void)q;
}

void either(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q || n == 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

// Two callers, not one: the cost of a function grows with the number of such calls in it, and one with all
// seven calls below got no verdict in 300 s
void callers_members(void)
{
  struct S s = {1, 2};
  not_below(&s.y, &s.x);
  chosen(&s.x, &s.y, 1);
  chosen(&s.y, &s.x, 2);
  either(&s.x, &s.y, 1);
}

void callers_apart(void)
{
  int a[2] = {0, 0};
  int u = 0;
  int v = 0;
  not_below(&u, &v);
  one_array(&a[0], &a[1]);
  either(&a[0], &a[1], 0);
}
