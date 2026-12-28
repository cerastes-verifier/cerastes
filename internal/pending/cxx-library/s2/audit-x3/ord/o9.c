#include <cerastes.h>
#include <limits.h>
/* typical X-macro table and a generated enum */
#define COLORS(X) X(RED, 1) X(GREEN, 2) X(LAST, INT_MAX)
#define AS_ENUM(n, v) COLOR_##n = v,
enum color { COLORS(AS_ENUM) };
#define AS_CASE(n, v) case COLOR_##n: return v;
int val(enum color c) { switch (c) { COLORS(AS_CASE) } return 0; }
int main(void) { return 0; }
