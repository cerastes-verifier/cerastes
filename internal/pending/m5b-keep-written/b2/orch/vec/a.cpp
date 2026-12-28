#include <cerastes.h>
#include <vector>
int f() { CERASTES_CHECK(cerastes::seq<int>{}.size() == 0); return 0; }
