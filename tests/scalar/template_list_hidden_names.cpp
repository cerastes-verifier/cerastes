// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (ii), narrowed: a parameter or a local named like a class of the program does not refuse a list that stands in no bracket but the braces of namespaces and of `extern "C"`, with no `(` since its declaration began, or one that writes `struct`. The twins are reject_template_list_hidden_name.cpp (the same names where they can be seen) and template_list_hidden_names_wrong.cpp (other values).
#include <cerastes.h>
#include <type_traits>
#include <vector>

struct node { int v; node* next; };
struct point { int x; int y; int z; };
struct S { int v; int w; };

int of_the_parameter(struct node* node)
    CERASTES_REQUIRES(node == nullptr)
    CERASTES_ENSURES(r, r == 0)
{
    return node != nullptr;
}

// The list of each typedef below is where no parameter or local can be seen.
typedef std::vector<node> Nodes;
typedef std::remove_const_t<node> Node;

struct point of_the_point(int x);

int of_a_prototype(int point)
    CERASTES_ENSURES(r, r == point)
{
    return point;
}

typedef std::vector<point> Points;
typedef std::remove_const_t<point> Point;

int of_a_local(int n)
    CERASTES_REQUIRES(n == 5)
    CERASTES_ENSURES(r, r == 5)
{
    S S = {n, 0};
    return S.v + S.w;
}

typedef std::vector<S> Ss;

namespace app
{
typedef std::remove_const_t<S> Same;
}

extern "C"
{
typedef std::vector<node> FromC;
}

int of_the_sizes()
    CERASTES_ENSURES(r, r == 36)
{
    return (int)sizeof(Node) + (int)sizeof(Point) + (int)sizeof(app::Same);
}

int of_the_pointers()
    CERASTES_ENSURES(r, r == 32)
{
    return (int)(sizeof(Nodes*) + sizeof(Points*) + sizeof(Ss*) + sizeof(FromC*));
}

int of_a_written_class(struct node* node)
    CERASTES_REQUIRES(node == nullptr)
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::vector<struct node>*) + (node != nullptr);
}
