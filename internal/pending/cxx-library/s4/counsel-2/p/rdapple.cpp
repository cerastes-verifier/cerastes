#include <cerastes.h>
#include <string>
#undef _LIBCPP_USING_DEV_RANDOM
#define _LIBCPP_USING_ARC4_RANDOM
#define __APPLE__ 1
#include <__random/random_device.h>
#undef __APPLE__
CERASTES_BUILT_WITH_LIBCXX(21);
int main() { return sizeof(std::random_device); }
