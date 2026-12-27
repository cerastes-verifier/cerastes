// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L25
// twin: tests/memory/null_written_forms.cpp
// Pins: question 2018: a computed null as the initial value of an object of static storage in a function, or as a member of a `static const` structure that is read by name; both verified on `main`
#include <array>
#include <string>
#include <cerastes.h>

// 24 bytes for the front end's libc++, 32 for libstdc++: the g++ binary's pointer is `(int*)8`, not null
#define N ((int*)(sizeof(std::string) - 24))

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
