#include <cstddef>
#include <cerastes.h>
#include "h.h"
#define static_assert(c, m) void probe(int (*)[sizeof(m)])
#include "h.h"
int main() { return 0; }
