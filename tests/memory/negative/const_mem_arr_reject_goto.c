// expect: rejected cerastes-unsupported_statement @ L16
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_mem_arr_local.c
// Pins: a `goto` over the declaration of an array of structures with a `const` member skips its freeze
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int f(int n)
{
  if (n > 0) {
    goto out;  // <- here
  }
  struct item stock[2] = {{10, 5}, {11, 5}};
  stock[0].count = 1;
  return stock[0].count;
out:
  return n;
}
