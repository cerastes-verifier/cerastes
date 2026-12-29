// expect: rejected cerastes-unsupported_statement @ L18
// expect: frontend-warning var_with_uninitialized_field @ L17
// c-only: C++ deletes the default constructor of a class with a `const` member
// twin: tests/memory/const_mem_arr_local.c
// Pins: a `case` label behind an array of such structures without an initializer: it is frozen at its declaration
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int f(int n)
{
  switch (n) {
    struct item a[2];  // <- warns
  case 0:  // <- here
    a[0].count = 1;
    return a[0].count;
  default:
    return 0;
  }
}
