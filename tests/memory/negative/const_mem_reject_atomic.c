// expect: rejected cerastes-unsupported_declaration @ L10
// c-only: _Atomic is a keyword in C only
// twin: tests/memory/const_mem_local_list.c
// Pins: a `const _Atomic` member stays refused
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct s {
  const _Atomic int id;  // <- here
  int count;
};

int ident(int a)
{
  return a;
}
