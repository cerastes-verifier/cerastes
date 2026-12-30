#include <vector>
#include <cerastes.h>
struct node { int v; struct node* next; };
int g(struct node* node) CERASTES_REQUIRES(node == nullptr) { return 0; }
typedef std::vector<struct node> A;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
