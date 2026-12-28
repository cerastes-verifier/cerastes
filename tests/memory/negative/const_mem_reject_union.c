// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a union with a `const` member stays refused as a union
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

union u {  // <- here
  const int id;
  int count;
};

int ident(int a)
{
  return a;
}
