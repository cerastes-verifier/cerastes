#include <type_traits>
static int *kept;
void put(int *f) { kept = f; }
void setup();
extern "C" int *get() { setup(); return kept; }
