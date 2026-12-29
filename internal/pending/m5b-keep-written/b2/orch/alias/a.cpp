#include <cerastes.h>
struct Node { int v; int w; };
typedef struct Node Node_t;
using P = Node;
Node_t make() CERASTES_ENSURES(r, r.v == 0) { return Node_t{}; }
int f() CERASTES_ENSURES(r, r == 0) { P p = P{}; return p.v; }
int main() { Node_t n = make(); return n.v + f(); }
