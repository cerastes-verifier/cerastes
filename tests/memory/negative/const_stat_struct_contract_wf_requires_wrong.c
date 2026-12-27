// expect: error precondition @ L35
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract_wf.c
// Pins: a `requires` states a wrong value of a `const` member, which makes the function never callable: the call fails (the `ensures` under it is not reached)
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

enum mode { OFF, ON };

struct inner {
  int d;
};

struct config {
  int n;
  bool on;
  enum mode m;
  int *to;
  struct inner in;
  int big;
};

static int cell = 1;
static const struct config K = {3, true, ON, &cell, {5}, 1000000};

static void never(void)
    CERASTES_REQUIRES(K.n == 6)
    CERASTES_ENSURES(1 / (K.n - 6) == 0)
{
}

int main(void)
{
  never();  // <- here
  return 0;
}
