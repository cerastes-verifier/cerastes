// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L25
// twin: tests/memory/null_written_forms.cpp
// verify-options: --stdlib=libstdc++
// Pins: question 2018: the computed null of null_computed_static_wrong.cpp written with the number of libstdc++, `sizeof(std::string) - 32` (32 there, 24 under libc++). Tied to libstdc++ (record 0083 item 9): the computed null is 0 only there.
#include <array>
#include <string>
#include <cerastes.h>
// 24 bytes for the front end's libc++, 32 for libstdc++: the g++ binary's pointer is `(int*)8`, not null
#define N ((int*)(sizeof(std::string) - 32))

struct S { int* p; int n; };

static const S K = {N, 1};  // <- here

int* of_a_static_structure()
    CERASTES_ENSURES(r, r == nullptr)
{
  return K.p;
}

int a_static_local()
    CERASTES_ENSURES(r, r == 1)
{
  static int* p = N;  // <- here
  return p == nullptr ? 1 : 2;
}
