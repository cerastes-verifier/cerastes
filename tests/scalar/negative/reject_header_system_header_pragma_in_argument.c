// expect: rejected cerastes-system_header_pragma_in_verify @ tests/scalar/headers/system_header_pragma_in_macro_argument.h:L4
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4: the pragma inside the argument of a macro in an own header is still refused (the walk reads the front end's file records, not the spelling; re-read R5 note 2)
#include <cerastes.h>

#include "../headers/system_header_pragma_in_macro_argument.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
