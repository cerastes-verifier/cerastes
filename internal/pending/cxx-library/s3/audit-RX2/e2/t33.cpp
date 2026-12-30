#include <vector>
#include <map>
#include <cerastes.h>
using namespace std; struct value { int x; }; struct item { int y; }; struct state { int x; }; struct info { int x; }; typedef vector<value> A; typedef map<int, item> B; typedef vector<state> C; typedef vector<info> D;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
