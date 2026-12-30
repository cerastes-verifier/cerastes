// expect: error postcondition @ L19
// expect: error postcondition @ L25
// expect: error postcondition @ L31
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_hidden_names.cpp
// Pins: record 0084 C9 (ii), narrowed: the classes that the accepted lists name are the program's own, with the sizes the compilers give them.
#include <cerastes.h>
#include <type_traits>
#include <vector>

struct node { int v; node* next; };
int of_the_parameter(struct node* node) { return 0; }
typedef std::remove_const_t<node> Node;
typedef std::vector<node> Nodes;

int of_the_size()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(Node);  // <- here
}

int of_the_pointer()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(Nodes*);  // <- here
}

int of_a_written_class(struct node* node)
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::vector<struct node>*);  // <- here
}
