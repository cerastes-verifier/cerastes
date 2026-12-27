// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L38
// expect: rejected cerastes-unsupported_expression @ L46
// mode: c++20
// twin: tests/scalar/static_assert_skipped.cpp
// Pins: Audit R's re-read item 2: a concept whose definition holds a lambda that names a parameter of its requires-expression is folded wrongly by the front end (`false`; clang and g++ say true), so the wrong value must reach nothing: the concept is a template, and every concept-id in code, a contract, an enumerator, an array bound, a `case` label and a type under `sizeof` is refused
#include <cerastes.h>

template <class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };  // <- concept

int in_body()
{
  return KL<int> ? 0 : 1;  // <- body
}

int in_contract()
    CERASTES_ENSURES(r, r == (KL<int> ? 0 : 1))  // <- contract
{
  return 1;
}

enum E { value = KL<int> };  // <- enumerator

int in_bound()
{
  int a[KL<int> + 1];  // <- bound
  a[0] = 0;
  return a[0];
}

int in_case(int x)
{
  switch (x) {
  case KL<int>:  // <- case
    return 1;
  }
  return 0;
}

int in_sizeof()
{
  return sizeof(char[KL<int> + 1]);  // <- sizeof
}
