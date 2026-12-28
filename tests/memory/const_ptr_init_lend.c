// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11, "A lend through `gp`": to a callee that does not name K the lend is one of the held share (a cell and a range); to a callee that names K it holds when `gp` points elsewhere (after `gp = &x`, after `gp = M`), for an empty range too
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: the empty range's row while `gp` points into K
// Corrected after the first run of the built code: an empty range lent while `gp` points into K is `permission` (the lent amount is zero): pinned by `negative/const_ptr_init_lend_empty_range.c`
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static int x = 4;
static const int *gp = K;

static int value_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int second_of(const int *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[1])
{
  (void)n;
  return p[1];
}

static int of_k(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == K[0])
{
  (void)p;
  return K[0];
}

static int of_k_range(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == K[0])
{
  (void)p;
  (void)n;
  return K[0];
}

static int of_gp(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(*gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(*gp) && r == *gp)
{
  return *gp;
}

int main(void)
{
  int a = value_of(gp);
  int b = second_of(gp, 3);
  CERASTES_CHECK(a == 1 && b == 2);
  gp = &x;
  int d = of_k(gp);
  int e = of_gp();
  CERASTES_CHECK(d == 1 && e == 4);
  gp = M;
  int c = of_k_range(gp, 0);
  int f = of_k_range(gp, 3);
  CERASTES_CHECK(c == 1 && f == 1);
  return a + b + c + d + e + f - 10;
}
