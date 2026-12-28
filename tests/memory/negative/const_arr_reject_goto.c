// expect: rejected cerastes-unsupported_statement @ L20
// expect: rejected cerastes-unsupported_statement @ L31
// expect: rejected cerastes-unsupported_statement @ L42
// mode: c23
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_arr_local_before.c
// Pins: a `goto` over the declaration of a frozen array of structures, of a matrix and of a `bool` array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int structs(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const struct P t[2] = {{1, 2}};
  return t[0].x;
in:
  return 0;
}

int rows(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const int m[2][2] = {{1, 2}};
  return m[0][0];
in:
  return 0;
}

int flags(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const bool b[2] = {true};
  return b[0];
in:
  return 0;
}
