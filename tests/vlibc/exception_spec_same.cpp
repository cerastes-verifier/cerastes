// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// twin-exempt: the other specification is a rejected test (negative/exception_spec_*.cpp)
// Pins: record 0011, amendment of 2026-12-28, (2): a declaration that says the same as every declaration of the function outside the program is not refused: `noexcept`, `noexcept(true)` and a `noexcept` function type by its alias beside glibc's `noexcept` (`throw()` is not pinned here: the front end warns, and a `verified` test is warning-free), nothing beside glibc's `puts`, which says nothing, before and after the include, in another namespace and in a nested one.
// Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
extern "C" int puts(const char *s);
#include <stdio.h>
#include <stdlib.h>
#include <cerastes.h>

extern "C" void abort(void) noexcept;
extern "C" int puts(const char *s);
extern "C" void exit(int status) noexcept(true);

using plain_noexcept = void() noexcept;
extern "C" plain_noexcept abort;

namespace my
{
extern "C" void abort(void) noexcept;
namespace deeper
{
extern "C"
{
void abort(void) noexcept;
}
}
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
