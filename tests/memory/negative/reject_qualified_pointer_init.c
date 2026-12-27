// expect: rejected bad_initializer_type @ L13
// c-only: C++ accepts this conversion (qualification conversion, ptrptr_const_both.cpp); in C the front end rejects it here
// twin: tests/memory/ptrptr_const_middle.c
// Pins: 0040 item 2 (P62 H2): in C an int ** given to a const int *const * initializer is the front end's own error at the merged fork (#144, raised from a warning; GCC 16 errors, clang warns). The encoder's refusal of the same conversion is pinned by reject_qualified_pointer_return.c
#include <cerastes.h>
#include <stddef.h>

int qualified_init(void)
{
  int x = 0;
  int *p = &x;
  int **pp = &p;
  const int *const *cq = pp;
  return cq == NULL;
}
