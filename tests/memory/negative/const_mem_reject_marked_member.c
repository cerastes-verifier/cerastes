// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/const_mem_pointer.c
// Pins: a `const` member that is itself marked stays refused
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct s {
  CERASTES_REF_TO_UNINIT int *const p;  // <- here
};

int ident(int a)
{
  return a;
}
