// expect: rejected cerastes-unsupported_expression @ L21
// mode: c++20
// twin: tests/memory/static_local_ext_pure_constant_local.cpp
// Pins: the body of a `pure` function that nothing applies takes the address of a system template's static member that holds a `static` function of this file. Another file
// defines `get` as `return peek();`, so `*get()` is the local of `slot`: `CERASTES_CHECK(*p == 3)` verified where `*p` is 5
// Written for record 0076 item 8 (question 834) after the re-read of Part S2 found it (edg-backend-g)
#include <cerastes.h>
#include <stddef.h>
#include <type_traits>

extern "C" int* get()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

static int* slot()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

[[cerastes::pure]] int* peek() { int* (*const* f)() = &std::integral_constant<int* (*)(), slot>::value; return (*f)(); }  // <- here

int main()
{
  int* p = slot();
  int* g = get();
  *p = 3;
  *g = 5;
  CERASTES_CHECK(*p == 3);
  return *p == 3 ? 0 : 1;
}
