// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/const_array_contract.c
// Pins: the twin's ensures with the bound 1 <= r <= 3 (off by one: T[2] is 4) fails at the return (the body returns T[i])
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
// Corrected after its first run (question 160): the first run (edg-backend-c4, Silicon) also reported an overflow of `T[i] + 1` in the ensures (inside the contract T[i] is any int above 0), a second error; the ensures is now the twin's with a bound one too small, which has no arithmetic: one designed error at the return
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && T[i] > 0)
    CERASTES_ENSURES(r, r == T[i] && 1 <= r && r <= 3)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(0);
  (void)v;
  return 0;
}
