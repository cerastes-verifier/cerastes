#include <type_traits>
int a = (int)sizeof(std::remove_const<int>::type);
int f(int n) { return (int)sizeof(std::remove_const<int>::type) + n; }
