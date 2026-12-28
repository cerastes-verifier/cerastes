// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L38
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_expression @ L59
// expect: rejected cerastes-unsupported_expression @ L66
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L85
// expect: rejected cerastes-unsupported_expression @ L92
// expect: rejected cerastes-unsupported_expression @ L102
// expect: rejected cerastes-unsupported_expression @ L108
// expect: rejected cerastes-unsupported_expression @ L116
// expect: rejected cerastes-unsupported_expression @ L123
// expect: rejected cerastes-unsupported_expression @ L129
// expect: rejected cerastes-unsupported_expression @ L131
// twin: tests/memory/null_written_forms.cpp
// verify-options: --stdlib=libc++
// Pins: question 2018, record 0084 C1 (a): a null pointer that the front end computed is refused wherever its zero would be read: a return, an initialization, an assignment, an argument, a comparison, a member, a temporary, an element, a condition, `!`, a function pointer, a conditional. Every function but the last two verified on `main`. Tied to libc++ (record 0083 item 9): `sizeof(std::string) - 24`, the computed null it pins, is 0 only under libc++ (8 under libstdc++).
#include <array>
#include <string>
#include <cerastes.h>
// 24 bytes for the front end's libc++, 32 for libstdc++: the g++ binary's pointer is `(int*)8`, not null
#define N ((int*)(sizeof(std::string) - 24))

struct S { int* p; int n; };
static int g;
static int h;

int* returned()
    CERASTES_ENSURES(r, r == nullptr)
{
  return N;  // <- here
}

int initialized()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = N;  // <- here
  return p == nullptr ? 1 : 2;
}

int assigned()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = &g;
  p = N;  // <- here
  return p == nullptr ? 1 : 2;
}

static int is_null(int* p)
    CERASTES_ENSURES(r, r == (p == nullptr ? 1 : 2))
{
  return p == nullptr ? 1 : 2;
}

int an_argument()
    CERASTES_ENSURES(r, r == 1)
{
  return is_null(N);  // <- here
}

int compared()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = nullptr;
  return p == N ? 1 : 2;  // <- here
}

int* a_member()
    CERASTES_ENSURES(r, r == nullptr)
{
  S s = {N, 1};  // <- here
  return s.p;
}

int* of_a_temporary()
    CERASTES_ENSURES(r, r == nullptr)
{
  return S{N, 1}.p;  // <- here
}

int* an_element()
    CERASTES_ENSURES(r, r == nullptr)
{
  int* t[2] = {N, &g};  // <- here
  return t[0];
}

int a_condition()
    CERASTES_ENSURES(r, r == 2)
{
  if (N)  // <- here
  {
    return 1;
  }
  return 2;
}

int negated()
    CERASTES_ENSURES(r, r == 1)
{
  return !N ? 1 : 2;  // <- here
}

int* the_size_of_an_array_class()
    CERASTES_ENSURES(r, r == nullptr)
{
  return (int*)(sizeof(std::array<int, 1>) - 4);  // <- here
}

typedef int (*callback)(int);

int a_function_pointer()
    CERASTES_ENSURES(r, r == 1)
{
  callback p = (callback)(sizeof(std::string) - 24);  // <- here
  return p == nullptr ? 1 : 2;
}

int* address_arithmetic()
    CERASTES_ENSURES(r, r == nullptr)
{
  return (&g + 1 == &h) ? &g : nullptr;  // <- here
}

int a_named_computed_pointer()
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int* computed = N;  // <- here
  int* p = nullptr;
  return p == computed ? 1 : 2;  // <- here
}
