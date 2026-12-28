// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a `mutable` member beside a `const` one stays refused (C++ class features)
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct s {
  const int id;
  mutable int hits;  // <- here
};

int ident(int a)
{
  return a;
}
