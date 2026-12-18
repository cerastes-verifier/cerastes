// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_declared.c
// Pins: the declared table's first element claimed to be 2 fails the postcondition at the return
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
const int table[3] = {1, 2, 3};

int first(void)
    CERASTES_ENSURES(r, r == 2)
{
  return table[0];  // <- here
}

int ident(int a)
{
  return a;
}
