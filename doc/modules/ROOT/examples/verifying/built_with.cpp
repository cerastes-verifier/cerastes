// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++-16
// The build's check (record 0083 item 6): the line refuses the file in a build with another C++ library, another major version or a switch that changes the library's classes. Its must-fail twins stand in tests/annotations/negative/build_check_*.cpp.
// tag::source[]
#include <cerastes.h>
#include <string>

CERASTES_BUILT_WITH_LIBSTDCXX(16);

int buffer_size() CERASTES_ENSURES(r, r == 32)
{
  [[maybe_unused]] char image[sizeof(std::string)] = {};
  return static_cast<int>(sizeof image);
}
// end::source[]
