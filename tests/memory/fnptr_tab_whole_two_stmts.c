// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F1: a mutable table held whole (`reads(gt)`), lent in two statements: its elements stay known
// From Re-read R3's probes (M4.7 session 5, question 749)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop gt[2] = {inc, dec};

static int rdg(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt))
{
  return gt[0] != NULL;
}

int main(void)
{
  int r = rdg() == 1;
  int q = rdg() == 2;
  r = r == q;
  CERASTES_CHECK(gt[1] == dec);
  return r;
}
