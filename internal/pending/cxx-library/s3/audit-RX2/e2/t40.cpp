#include <map>
#include <string>
#include <cerastes.h>
typedef std::map<std::string, int, std::less<>> M; typedef M::iterator I; typedef std::pair<M::iterator, bool> R;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
