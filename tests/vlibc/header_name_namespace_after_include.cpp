// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the refusals of the namespace are rejected tests (negative/header_name_namespace_*.cpp)
// Pins: record 0083 item 10: the namespace forms are the build's too where it reads `<cerastes.h>` first.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <cerastes.h>

namespace cerastes {}
namespace c = cerastes;
using namespace cerastes;

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
