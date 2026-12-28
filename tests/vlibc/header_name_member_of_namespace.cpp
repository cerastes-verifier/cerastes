// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the refusals of the namespace are rejected tests (negative/header_name_namespace_*.cpp)
// Pins: record 0083 item 10: the members of the namespace `cerastes` are no names of the rule: a local `old` behind a bare `<cstdlib>` is the program's own. A written-out annotation behind a bare header is not tested here: a positive under tests/vlibc/ is native-ok, and a compiler's `-Werror` refuses the unknown attribute.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <cstdlib>

int arm(void)
{
  int old = 3;
  return old;
}
