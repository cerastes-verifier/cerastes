// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_hidden_names.cpp
// Pins: record 0084 C9 (ii), narrowed, and its price: inside a function, a parameter list or a declaration that has a `(`, a name that a parameter or a local of the program has refuses the list, in another function too: write `struct node`.
#include <cerastes.h>
#include <vector>

struct node { int v; node* next; };
struct S { int v; };
int of_the_parameter(struct node* node) { return 0; }
int of_a_local(int n) { S S = {n}; return S.v; }

int in_a_body()
    CERASTES_ENSURES(r, r == 8)
{
    // The class is meant here: no `node` of another function can be seen.
    typedef std::vector<node> Local;  // <- here
    return (int)sizeof(Local*);
}

int after_a_local()
    CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::vector<S>*); }  // <- here

int in_a_default_argument(int k = (int)sizeof(std::vector<node>*));  // <- here
// A `(` before the list, in the same declaration.
typedef void (*Callback)(std::vector<node>*);  // <- here
