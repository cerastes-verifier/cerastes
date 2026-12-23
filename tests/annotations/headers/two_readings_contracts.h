// A header of the program for tests/annotations/two_readings_header.c (question 1020): a `#pragma`, a macro that copies its argument and a contract wrapper.
#pragma once
#include <cerastes.h>

#define TWO_READINGS_ID(...) __VA_ARGS__
#define TWO_READINGS_SMALL(x) CERASTES_REQUIRES(0 <= (x) && (x) <= 100)

static inline int two_readings_twice(int x)
    TWO_READINGS_SMALL(x)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return x + x;
}
