#include <type_traits>
static int *(*kept)();
void keep(int *(*f)()) { kept = f; }
void setup();
extern "C" int *get() { setup(); return kept(); }
