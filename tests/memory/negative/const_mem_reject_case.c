// expect: rejected cerastes-unsupported_statement @ L19
// expect: frontend-warning var_with_uninitialized_field @ L18
// c-only: C++ deletes the default constructor of a class with a `const` member
// twin: tests/memory/const_mem_exit_before.c
// Pins: a structure with a `const` member, without an initializer, before the first `case` label
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(int n)
{
  switch (n) {
    struct item a;  // <- warns
  case 0:  // <- here
    (void)&a;
    return 1;
  default:
    return 0;
  }
}
