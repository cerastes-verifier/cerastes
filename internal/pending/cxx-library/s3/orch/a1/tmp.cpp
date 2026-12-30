#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2; typedef std::remove_const<int>::type earlier3; typedef std::remove_const<char>::type earlier4; typedef std::add_const<int> e5; typedef std::add_const<char> e6; typedef std::type_identity_t<int> e7; typedef std::type_identity_t<char> e8;
char (*fp)[sizeof(x)] = 1;
