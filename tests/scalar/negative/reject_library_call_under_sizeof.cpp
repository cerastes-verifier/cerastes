// expect: rejected cerastes-side_effect_not_evaluated @ L7
// twin: tests/scalar/library_class_size_libcxx.cpp
// Pins: record 0083 item 7 (b), record 0020 item 5: a call of a member of a library class under `sizeof` stays refused.
#include <string>
#include <cerastes.h>

int of_a_call(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::string().size()); }  // <- here
