// expect: error permission @ L43
// expect: error permission @ L50
// expect: error permission @ L57
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_lend.c
// Pins: record 0078 item 11, "A lend through `gp`": to a callee that names K (by `of_k`, by a range of one element, or by reading `*gp` beside `gp`) the whole group is asked, so while `gp` points into K nothing is left to lend
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at the three calls (the own amount of the cell and the range's row, not Silicon's precondition failure); UNSURE: the range call's category
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static int x = 4;
static const int *gp = K;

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
  int r = M[0] + x;
  return of_k(gp) + r;  // <- here
}

int one_element(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  return of_k_range(gp, 1);  // <- here
}

int through_gp(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  return of_gp();  // <- here
}
