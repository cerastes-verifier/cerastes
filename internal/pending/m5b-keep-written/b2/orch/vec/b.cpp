#include <cerastes.h>
#include <cstddef>
int f() { CERASTES_CHECK(cerastes::seq<std::size_t>{}.size() == 0); return 0; }
