// expect: verified
// expect: native-ok
// Pins: record 0084 C7 (v), the accepted side for classes: a plain typedef or alias of a structure of a verified file, through other such names too, names a class, whose own name the value keeps, so `Node_t{}` and `P{}` are accepted, as is a structure's own name (the
// encoder tells the scan what each name of the program is). `main` runs each function to the value that its contract states. The twin: negative/empty_braces_of_a_structure_alias_wrong.cpp
#include <cerastes.h>

struct Node { int v; int w; };
struct Point { int x; int y; };
struct S { int s; };
typedef struct Node Node_t;
using P = Point;
using Q = Node_t;
typedef struct { int a; } Unnamed;
using R = Unnamed;

Node_t of_a_typedef() CERASTES_ENSURES(r, r.v == 0) { Node_t n = Node_t{}; n.v = n.w + 0; return n; }

int of_an_alias()
    CERASTES_ENSURES(r, r == 0)
{
  P p = P{};
  return p.x;
}

int of_an_alias_of_a_typedef()
    CERASTES_ENSURES(r, r == 0)
{
  Q q = Q{};
  return q.w;
}

int of_an_alias_of_an_unnamed_structure()
    CERASTES_ENSURES(r, r == 0)
{
  R s = R{};
  return s.a;
}

int of_the_structures_own_names()
    CERASTES_ENSURES(r, r == 0)
{
  Node n = Node{};
  S one = S{};
  Unnamed u = Unnamed{};
  return n.v + one.s + u.a;
}

int main()
    CERASTES_ENSURES(r, r == 0)
{
  Node_t n = of_a_typedef();
  if (n.v != 0 || of_an_alias() != 0 || of_an_alias_of_a_typedef() != 0 || of_an_alias_of_an_unnamed_structure() != 0 || of_the_structures_own_names() != 0)
  {
    return 1;
  }
  return 0;
}
