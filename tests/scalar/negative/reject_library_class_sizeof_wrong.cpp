// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L55
// twin: tests/scalar/constant_written_literals.cpp
// verify-options: --stdlib=libc++
// Pins: record 0020, question 1614 (Audit N): `sizeof` and `alignof` of a class of a system header, also through a reference or an alias, are the front end's library's, and the program's may have another. Tied to libc++ (record 0083 item 9): the sizes it pins are libc++'s (`sizeof(std::string)` is 24 there and 32 under libstdc++); until session 3 of the C++ library row removes this refusal, and then this file.
#include <string>
#include <cerastes.h>
// with libstdc++ the compilers return 0 and `a[32]` is written behind the array; with libc++ they return 7
int written_behind_an_array(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[32] = {};
  a[sizeof(std::string)] = 7;  // <- here
  return a[24];
}

// the compilers return 32 with libstdc++ and 24 with libc++
int returned(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 24)
{
  return (int)sizeof(std::string);  // <- here
}

// a reference has the size of the class: with libstdc++ the compilers return 0 and `a[32]` is written behind the array; with libc++
// they return 7
int through_a_reference(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[32] = {};
  a[sizeof(std::string&)] = 7;  // <- here
  return a[24];
}

// the alignment of a library class is refused as its size is; here both libraries give 8
int alignment(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  return static_cast<int>(alignof(std::string));  // <- here
}

// an alias names the same class: the compilers return 32 with libstdc++ and 24 with libc++
using Text = std::string;

int through_an_alias(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 24)
{
  return static_cast<int>(sizeof(Text));  // <- here
}

