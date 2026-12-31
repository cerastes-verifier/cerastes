#include <cstddef>
#include <cerastes.h>
#include "h2.h"
#define OPEN
#define STR(x) #x
#define ID(x) static_assert(true, STR(x));
#include "h2.h"
int main() { return 0; }
