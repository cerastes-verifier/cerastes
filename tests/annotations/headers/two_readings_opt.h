// A header of the program for tests/annotations/negative/two_readings_header.c (question 1020): the annotation changes the program in the header.
#pragma once
#include <cerastes.h>

#define TWO_READINGS_OPT(...) __VA_OPT__(+ 1)

static inline int two_readings_one(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1 TWO_READINGS_OPT(CERASTES_CHECK(1));
}
