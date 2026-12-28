// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a reference member stays refused
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct s {
  const int &r;  // <- here
};

int ident(int a)
{
  return a;
}
