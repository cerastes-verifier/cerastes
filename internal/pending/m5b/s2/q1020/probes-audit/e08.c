#include <cerastes.h>
#ifndef CERASTES_ATTRIBUTES_
_Static_assert(0, "cerastes.h: the cerastes front end is running (__CERASTES__ is defined) but the cerastes attributes are not available (check that __cplusplus, __STDC_VERSION__ and __has_cpp_attribute / __has_c_attribute were not changed); contracts would be dropped");
#endif
int f(int a) CERASTES_ENSURES(r, r == a) { return a; }
