// expect: error out-of-bounds @ L13
// expect: error postcondition @ L22
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: the bound that holds a call has its value: an index one past it is out of bounds, and the size of the overload that is not selected (`which(long)`, 8) is a false claim
#include <cerastes.h>
int one(int k);
int which(int);
long long which(long);

int of_a_call()
{
  int b[sizeof(one(1)) / sizeof(int)] = {};
  int i = 1; b[i] = 1;  // <- 1
  return b[0];
}

int of_a_selected_overload()
    CERASTES_ENSURES(r, r == 8)
{
  int b[sizeof(which(0))] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]);  // <- 2
}
