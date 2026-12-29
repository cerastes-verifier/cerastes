// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libstdc++
// twin-exempt: the refusal is a rejected test (negative/header_name_vlibc_cstdlib.cpp)
// Pins: record 0083 item 10: `<vlibc/cstdlib>` counts for its own guard. Tied to libstdc++: the guard `VLIBC_CSTDLIB` is defined only over libstdc++ (libc++'s own <cstdlib> reaches the shim by name), and the second pass showed the arm undefined under libc++.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <cerastes.h>
#include <vlibc/cstdlib>

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef VLIBC_CSTDLIB
  return 1;
#else
  return 2;
#endif
}
