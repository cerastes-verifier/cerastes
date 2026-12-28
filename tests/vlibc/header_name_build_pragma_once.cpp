// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0083 item 10, question 2156: an ordinary program of a `#pragma once` header included twice, over <cstdlib>, and a guarded header behind it is accepted.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include "headers/header_name_build_once.h"
#include "headers/header_name_build_use.h"
#include "headers/header_name_build_check.h"
#include "headers/header_name_build_once.h"

int k(int x)
{
  return x;  // <- fails
}

int h(int x)
{
  return x;
}

int twice(int x)
{
  return 2 * x;
}

int main()
{
  return 0;
}
