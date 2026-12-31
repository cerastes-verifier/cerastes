// expect: rejected cerastes-unsupported_type @ L7
// twin: tests/scalar/library_class_size_libcxx.cpp
// Pins: record 0083 item 7 (b), record 0084 C1: an enumerator of a library enumeration that no verified file declares is no constant of the program, in an array's bound as elsewhere.
#include <filesystem>
#include <cerastes.h>

int in_a_bound(void) CERASTES_ENSURES(r, r == 1) { char a[static_cast<int>(std::filesystem::perm_options::replace)] = {}; return (int)sizeof a + a[0]; }  // <- here
