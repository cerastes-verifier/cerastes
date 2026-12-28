// expect: error postcondition @ L13
// mode: c++20
// twin: tests/vlibc/header_name_build_pragma_once.cpp
// Pins: the twin of header_name_build_pragma_once: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include "../headers/header_name_build_once.h"
#include "../headers/header_name_build_use.h"
#include "../headers/header_name_build_check.h"
#include "../headers/header_name_build_once.h"

int k(int x)
{
  return x + 1;  // <- fails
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
