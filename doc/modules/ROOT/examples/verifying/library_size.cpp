// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// `sizeof` of a class of the C++ library is that of the library that the success line names (record 0083 item 7): `std::string` takes 32 bytes in libstdc++ and 24 in libc++.
// tag::source[]
#include <cerastes.h>
#include <string>

// a buffer for the bytes of one string object
int buffer_size() CERASTES_ENSURES(r, r == 32)
{
  [[maybe_unused]] char image[sizeof(std::string)] = {};
  return static_cast<int>(sizeof image);
}
// end::source[]
