// expect: rejected cerastes-unsupported_expression @ L13
// twin: tests/scalar/const_struct_copy_negative_member.c
// Pins: record 0084 C1 (e): the same copy where a member of the list was computed by the front end (`sizeof` of a library class, 24 with libc++ and 32 with
// libstdc++) is refused. The claim is the front end's value, so only the refusal fails the test
#include <string>
#include <cerastes.h>

struct S { int x; int y; };

int of_a_copy()
    CERASTES_ENSURES(r, r == 24)
{
  const S u = {(int)sizeof(std::string), 2};  // <- here
  S t = u;
  return t.x;
}
