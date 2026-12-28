// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C4: in the size of an array, a `sizeof` of an expression on C7's list is accepted as it is outside a bound, in C and C++, and the bound has the compilers' value: an object of the file, a dereference,
// arithmetic, an address and a member of a null pointer. (An operand that names a parameter or a local stays refused: negative/reject_array_bound_sizeof_local.c.) The twin: negative/array_bound_sizeof_everyday_wrong.c
#include <cerastes.h>

struct s { int a; long b; };

long g;
long* gp;
int i;

int of_an_object_of_the_file(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof g];
  return (int)sizeof b;
}

int of_a_dereference(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof(*gp)];
  return (int)sizeof b;
}

int of_arithmetic(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char b[sizeof(i + 1)];
  return (int)sizeof b;
}

int of_an_address(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof(&g)];
  return (int)sizeof b;
}

int of_a_member_of_a_null_pointer(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char b[sizeof(((struct s*)0)->b)];
  return (int)sizeof b;
}
