// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1 and 9: a block-scope `extern` declaration of a file-scope function pointer, spelled with a typedef, is compared with the file-scope one and accepted
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

int use(int x)
    CERASTES_REQUIRES(cerastes_reads(hook) && hook != NULL)
    CERASTES_ENSURES(cerastes_reads(hook))
{
  extern unop_fn *hook;
  return hook(x);
}
