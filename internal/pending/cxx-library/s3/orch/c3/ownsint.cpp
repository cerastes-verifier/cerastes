#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
int f(int *p) CERASTES_REQUIRES(cerastes::owns<int>(*p)) { return *p; }
