// expect: rejected cerastes-unsupported_statement @ L18
// (the front end's own warning of this jump is suppressed, record 0078 item 2)
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_mem_exit_before.c
// Pins: a `goto` over the declaration of a structure with a `const` member skips its freeze
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  struct item a = {1, 2};
  return a.id;
in:
  return 0;
}
