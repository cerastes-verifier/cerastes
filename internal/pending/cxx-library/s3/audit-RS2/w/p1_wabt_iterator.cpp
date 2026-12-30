#include <cerastes.h>
#include <cstddef>
#include <vector>
#include <wabt/binary-writer-spec.h>
int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(wabt::LocalTypes::const_iterator); }
int g() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::vector<int>::const_iterator); }
int h() CERASTES_ENSURES(r, r == 24) { return (int)sizeof(wabt::LocalTypes); }
int k() CERASTES_ENSURES(r, r == 24) { return (int)sizeof(std::vector<wabt::LocalTypes>); }
