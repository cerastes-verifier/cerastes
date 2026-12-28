// expect: rejected cerastes-verifier_header_name @ L10
// expect: rejected cerastes-verifier_header_name @ L14
// mode: c23
// c-only: in C++ libstdc++'s own <stdlib.h> and <cstdlib> find no C declarations once glibc's guard is defined (front-end errors)
// twin: tests/vlibc/header_name_included_after_shim.c
// Pins: record 0083 item 10, question 2130: behind `#define _STDLIB_H` the platform's `<stdlib.h>` is skipped, so `labs` is declared by vlibc's shim alone: a name only cerastes sees, and the program's own declaration of `labs` and its call read it. (A definition of it is refused by the older `annotation_reserved_library`.)
// Pre-registered from record 0083 item 10 and its "Tests" before the run (the form is a declaration: see the reason above).
#define _STDLIB_H
#include <stdlib.h>
long labs(long x);  // <- here

int arm(void)
{
  return (int)labs(-1L);  // <- here
}
