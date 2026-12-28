// A verified header: the braces that the check behind the macro expansion finds stand here, not in the file that includes it.
#include <cerastes.h>
#include <string>
#include <type_traits>

inline int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
inline int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }

inline int in_a_header() CERASTES_ENSURES(r, r == 1) { return g((std::conditional_t<(sizeof(std::string) == 24), int, long>{})); }
