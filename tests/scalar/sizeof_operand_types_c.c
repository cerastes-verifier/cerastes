// expect: verified
// expect: native-ok
// c-only: `(void*)0` as a null arm, compound literals, `__auto_type`, `typeof_unqual` are C
// Pins: record 0084 C7, question 2026: the C spellings on the list: a null arm as written (`0`, `(void*)0`), `nullptr`, a compound literal and a cast that write their type , a plain `const` name and a non-`const` lvalue under `__typeof__`, `_Alignof` of a type, a typedef, `__auto_type` and a deduced `auto`; a function pointer under `__typeof__`, compared, tested and as the arms of `?:`; an enumerator of an enumeration with a fixed type inside an operator; a statement expression that declares variables written with an integer or floating type; `__alignof__` and `sizeof` of types that are neither a function, `void` nor `_Atomic`; a call under `__typeof__` of a function that is declared again
#include <cerastes.h>

struct s { int a; long b; };
typedef long wide;
enum fixed : unsigned char { low = 1 };

int helper(int k) CERASTES_ENSURES(r, r == k) { return k; }
int other(int k) CERASTES_ENSURES(r, r == k) { return k; }

int of_a_typeof_of_a_function_address(void)
    CERASTES_ENSURES(r, r == 1)
{
  __typeof__(&helper) p = 0;
  return p == 0;
}

int of_operators_over_a_function_pointer(int x)
    CERASTES_ENSURES(r, r == 20)
{
  [[maybe_unused]] int (*fp)(int) = 0;
  return (int)(sizeof(fp == 0) + sizeof(fp != 0) + sizeof(!fp) + sizeof(fp && x) + sizeof(fp || x));
}

int of_conditionals_of_function_pointers(int x)
    CERASTES_ENSURES(r, r == 16)
{
  [[maybe_unused]] int (*fp)(int) = 0;
  return (int)(sizeof(x ? fp : 0) + sizeof(x ? &helper : &other));
}

int of_a_fixed_enumerator_inside_an_operator(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] __typeof__(low + 1) y = 0;
  return (int)(sizeof y + sizeof(low + 0));
}

int of_null_arms(int c, int* p)
    CERASTES_ENSURES(r, r == 12)
{
  return (int)(sizeof(*(c ? (void*)0 : p)) + sizeof(*(c ? p : (0))) + sizeof(*(c ? nullptr : p)));
}

int of_a_compound_literal_and_casts(int c)
    CERASTES_ENSURES(r, r == 28)
{
  return (int)(sizeof((struct s){0, 0}) + sizeof((wide)c) + sizeof((int){0}) - sizeof((char)c) + sizeof(char));
}

int of_a_const_name_and_an_unqualified_copy([[maybe_unused]] const int* p)
    CERASTES_ENSURES(r, r == 7)
{
  const int k = 3;
  __typeof__(k) first = 4;
  int second = 3;
  [[maybe_unused]] int* q = 0;
  __typeof__(*q) third = 0;
  third = 0;
  return first + second + third;
}

int of_a_typedef_and_deduced_types(void)
    CERASTES_ENSURES(r, r == 20)
{
  wide w = 0;
  [[maybe_unused]] __auto_type x = w;
  [[maybe_unused]] auto y = w;
  return (int)(sizeof(x) + sizeof(y) + _Alignof(int) - sizeof w + sizeof(__typeof__(w)) - _Alignof(int) + sizeof(int));
}

struct three { char a[3]; };

int of_a_statement_expression(void)
    CERASTES_ENSURES(r, r == 12)
{
  return (int)(sizeof(({ int t = 0; long u = t; double d = 0.0; (void)u; (void)d; t; })) + sizeof(({ long v = 1; v; })));
}

int of_types_without_atomic(void)
    CERASTES_ENSURES(r, r == 14)
{
  return (int)(__alignof__(int) + sizeof(struct three) + _Alignof(struct three) + sizeof(struct three[2]));
}

long twice(int k);
int of_a_redeclared_function(void)
    CERASTES_ENSURES(r, r == 8)
{
  __typeof__(twice(1)) x = 0;
  return (int)sizeof(x) + (int)x;
}

long twice(int k) CERASTES_ENSURES(r, r == 2L * k) { return 2L * k; }
