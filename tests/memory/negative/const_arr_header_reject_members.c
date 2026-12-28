// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/const_arr_header_members.h:L14
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/const_arr_header_members.h:L17
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/const_arr_header_members.h:L20
// mode: c23, c++20
// twin: tests/memory/const_arr_header.c
// Pins: question 841, decided narrow: a header's contract that reads a member of an element of the header's own `static const` table of structures, a cell of its `const` matrix and an element of its `const bool` array (M8)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include "../headers/const_arr_header_members.h"

int member(void)
{
  return 4;
}

int cell(void)
{
  return 3;
}

int flag(void)
{
  return 0;
}
