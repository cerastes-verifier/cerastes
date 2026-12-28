// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b): a mutable pointer global initialized with a `const` array's address: `main` reads through it after `program_start`; functions that say `gp == K`, a loop, a second pointer to the same block, a function that names only `gp`, and the loaded pointer lent for a range
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: the loop's `gp == K` and the read through `get`'s result
// Corrected after the first run of the built code: `get` says `gp == K` (without it its target is unknown and `return gp;` is `lifetime`)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;
static const int *gq = K;
static const int *gr = (&*K);
static const int *const kp = K;

static int second(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 2)
{
  return gp[1];
}

static int in_loop(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 2)
{
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && gp == K && (i == 0 ? r == 0 : r == 2))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    r = gp[1];
    i++;
  }
  return r;
}

static int second_of(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && r == a[1])
{
  return a[1];
}

static const int *get(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == gp)
{
  return gp;
}

int main(void)
{
  int a = gp[1];
  int b = gq[2];
  CERASTES_CHECK(a == 2 && b == 3);
  CERASTES_CHECK(gp == gq && gp == K);
  CERASTES_CHECK(gr == K && gp == kp);
  int c = second();
  int d = in_loop();
  const int *h = get();
  int e = h[0];
  int f = second_of(gq);
  CERASTES_CHECK(c == 2 && d == 2 && e == 1 && f == 2);
  return a + b + c + d + e + f + gr[0] + kp[1] - 15;
}
