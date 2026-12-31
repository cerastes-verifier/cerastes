#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define PASTE(a, b) a##b
#define PASTE2(a, b) PASTE(a, b)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#include "nonl.h"
;
static_assert(true, XSTR(
#include "./nonl.h"
));
int main() { return 0; }
