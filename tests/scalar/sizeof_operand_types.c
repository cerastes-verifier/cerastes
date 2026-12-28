// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C7, question 2026: the everyday operands of `sizeof`, `_Alignof` and `__typeof__` are on the list and stay accepted, in a value, a contract,
// a loop invariant, a bound, a `static_assert` and a `case` (a block-scope enumeration or structure is refused for itself, decisions 0018 item 2 and 0043). A function's name and a call of a function of the file under `__typeof__` stand on the list too. An operator over an enumeration under `sizeof` stays accepted (size and sign are the same). The twin claims other values at the same places
#include <cerastes.h>

struct s { int a; long b; };
enum color { red, green, blue };

int of_a_star(int* p)
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof *p;
}

int of_an_array_ratio(void)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] int a[3] = {1, 2, 3};
  return (int)(sizeof a / sizeof a[0]);
}

int of_a_member_of_a_null_pointer(void)
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(((struct s*)0)->b);
}

int of_a_structure_type(void)
    CERASTES_ENSURES(r, r == 16)
{
  return (int)sizeof(struct s);
}

int helper(int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

int of_a_typeof_of_a_function_and_of_its_call(void)
    CERASTES_ENSURES(r, r == 3)
{
  __typeof__(helper)* p = 0;
  __typeof__(helper(1)) y = 3;
  return p == 0 ? y : 0;
}

int of_a_typeof_of_a_name(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x)
{
  __typeof__(x) y = x;
  return y;
}

int of_a_typeof_of_an_effect(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  __typeof__(x++) y = x;
  return x + y;
}

int of_arithmetic(int a, int b, char c)
    CERASTES_ENSURES(r, r == 28)
{
  return (int)(sizeof(a + b * 2) + sizeof(-a) + sizeof(+c) + sizeof(a << 1) + sizeof(~b) + sizeof(1.5 + a));
}

int of_a_conditional(int c, int* p, const int* q, struct s first, struct s second)
    CERASTES_ENSURES(r, r == 36)
{
  return (int)(sizeof(c ? 1 : 2L) + sizeof(*(c ? p : q)) + sizeof(*(c ? p : 0)) + sizeof(c ? first : second) + sizeof(red));
}

int of_places_through_a_pointer(struct s* q)
    CERASTES_ENSURES(r, r == 36)
{
  [[maybe_unused]] int a[4] = {0};
  [[maybe_unused]] int x = 0;
  return (int)(sizeof(q->a) + sizeof(a[0]) + sizeof(&a[0]) + sizeof(&x) + sizeof(sizeof x) + alignof(int));
}

int of_an_effect_free_cast(int x)
    CERASTES_ENSURES(r, r == 12)
{
  return (int)(sizeof((long)x) + sizeof((char)x + 1));
}

int of_a_contract([[maybe_unused]] int* p)
    CERASTES_ENSURES(r, r == (int)sizeof(*p) && r == (int)sizeof(struct s) / 4 && sizeof r == sizeof p / 2)
{
  return (int)sizeof(int);
}

int of_a_loop_invariant(int n, [[maybe_unused]] int* p)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && sizeof(*p) == sizeof(int))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  return i;
}

int of_a_bound(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char b[sizeof(int)];
  return (int)sizeof b;
}

int of_a_static_assert(void)
    CERASTES_ENSURES(r, r == 4)
{
  int x = 0;
  static_assert(sizeof(x) == 4 && sizeof(int) == 4, "int is four bytes");
  return (int)sizeof x + (int)x;
}

int of_a_case(int n)
    CERASTES_REQUIRES(n == 4)
    CERASTES_ENSURES(r, r == 1)
{
  switch (n) {
  case sizeof(int):
    return 1;
  default:
    return 0;
  }
}

int of_an_operator_over_an_enumeration(void)
    CERASTES_ENSURES(r, r == 12)
{
  [[maybe_unused]] enum color c = green;
  return (int)(sizeof(-c) + sizeof(~c) + sizeof(c << 1));
}
