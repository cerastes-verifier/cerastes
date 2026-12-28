// expect: error postcondition @ L12
// expect: error postcondition @ L13
// twin: tests/scalar/empty_braces_of_a_structure_alias.cpp
// Pins: record 0084 C7 (v), the must-fail side of empty_braces_of_a_structure_alias.cpp: the value behind a structure's alias is the zero value, so another claim is reported and nothing is refused
#include <cerastes.h>

struct Node { int v; int w; };
struct Point { int x; int y; };
typedef struct Node Node_t;
using P = Point;

Node_t of_a_typedef() CERASTES_ENSURES(r, r.v == 1) { return Node_t{}; }  // <- 1
int of_an_alias() CERASTES_ENSURES(r, r == 1) { P p = P{}; return p.x; }  // <- 2
