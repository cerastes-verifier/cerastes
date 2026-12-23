// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_whole_two_stmts.c
// Pins: false alarm: record 0076 item 10, the read row's last sentence; M8: a table held whole, lent twice in one expression, loses its values, so a correct `check` fails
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
  int r = (rdg() == 1) == (rdg() == 2);
  CERASTES_CHECK(gt[1] == dec);  // <- here
  return r;
}
