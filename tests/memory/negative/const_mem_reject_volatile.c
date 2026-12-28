// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a `const volatile` member stays refused (the `volatile` branch behind the lifted `const` one)
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct s {
  const volatile int id;  // <- here
  int count;
};

int ident(int a)
{
  return a;
}
