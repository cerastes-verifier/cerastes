// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: C++ has no compatible types: the second declaration is its front end's error
// twin: tests/memory/own_text_redeclared_two_headers.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): two headers of one unit declare the function with different, compatible types; this file declares nothing and leans on the enumeration's range
#include <stdlib.h>
#include "../headers/own_text_redeclared_headers_disagree_enum.h"
#include "../headers/own_text_redeclared_headers_disagree_unsigned.h"  // <- here

int main(void)
{
  enum e v = mode_get();
  int k = 0;
  switch (v)
  {
    case A:
      k = 1;
      break;
    case B:
      k = 2;
      break;
  }
  CERASTES_CHECK(k != 0);
  if (k == 0)
  {
    exit(3);
  }
  return 0;
}
