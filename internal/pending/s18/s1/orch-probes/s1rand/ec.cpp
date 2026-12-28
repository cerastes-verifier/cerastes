#include "ec.h"
enum class e { A, B };
int g(int x) CERASTES_ENSURES(r, r == x) { return x; }
