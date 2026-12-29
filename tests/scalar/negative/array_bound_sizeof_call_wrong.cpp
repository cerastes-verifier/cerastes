// expect: error out-of-bounds @ L12
// expect: error postcondition @ L21
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: the bound that holds a call has its value: an index one past it is out of bounds, and the size of another type than the callee's (`long long`, 8) is a false claim
#include <cerastes.h>
int one(int k);
long long wide(int);

int of_a_call()
{
  int b[sizeof(one(1)) / sizeof(int)] = {};
  int i = 1; b[i] = 1;  // <- 1
  return b[0];
}

int of_a_wider_result()
    CERASTES_ENSURES(r, r == 4)
{
  int b[sizeof(wide(0))] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];  // <- 2
}
