// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), a header of the program with `#pragma once` and a contract wrapper stays accepted, `#pragma` lines included. The twin: negative/two_readings_header.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include "headers/two_readings_contracts.h"

int h(void)
    CERASTES_ENSURES(r, r == 4)
{
  return TWO_READINGS_ID(two_readings_twice(2));
}
