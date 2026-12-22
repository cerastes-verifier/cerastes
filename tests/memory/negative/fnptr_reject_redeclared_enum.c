// expect: rejected cerastes-annotation_mismatch @ L17
// mode: c23
// c-only: C's compatible enumeration types
// twin: tests/memory/fnptr_redeclared.c
// Pins: record 0076 items 1, 3: two declarations of one function give its parameter function types that C holds compatible (an enumeration and its integer type): they are two types
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum side
{
  LEFT,
  RIGHT
};

int call(int (*f)(enum side));
int call(int (*f)(unsigned))  // <- here
{
  return f != NULL;
}
