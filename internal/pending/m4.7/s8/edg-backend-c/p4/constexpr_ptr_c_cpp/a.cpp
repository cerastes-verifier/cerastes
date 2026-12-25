static int slot;
constexpr int *CP = &slot;
#include "h.h"
int *where() { return &slot; }
