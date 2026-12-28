// expect: rejected cerastes-unsupported_statement @ L21
// expect: rejected cerastes-unsupported_statement @ L33
// expect: frontend-warning declared_but_not_referenced @ L32
// mode: c23
// c-only: C++ makes a jump past a `const` declaration without an initializer a front-end error
// twin: tests/memory/const_arr_local_before.c
// Pins: a `case` behind the declaration of a frozen array of structures and of a matrix
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int structs(int n)
{
  switch (n) {
    const struct P t[2];
  case 0:  // <- here
    (void)t;
    return 1;
  default:
    return 0;
  }
}

int rows(int n)
{
  switch (n) {
    const int m[2][2];
  case 0:  // <- here
    ;
    return 1;
  default:
    return 0;
  }
}
