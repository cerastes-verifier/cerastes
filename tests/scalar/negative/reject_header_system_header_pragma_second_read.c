// expect: rejected cerastes-system_header_pragma_in_verify @ tests/scalar/headers/system_header_pragma_second_read.h:L2
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4: a header read twice, the pragma skipped the first time and live the second: the second reading is refused (re-read R5 note 2)
#include <cerastes.h>

#include "../headers/system_header_pragma_second_read.h"
#define HEADER_IS_SYSTEM 1
#include "../headers/system_header_pragma_second_read.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
