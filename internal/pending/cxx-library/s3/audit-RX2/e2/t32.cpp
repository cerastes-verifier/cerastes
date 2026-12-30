#include <vector>
#include <map>
#include <cerastes.h>
using namespace std; struct node { int x; }; struct Point { int x; int y; }; typedef vector<node> A; typedef map<int, Point> B; typedef vector<Point*> C;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
