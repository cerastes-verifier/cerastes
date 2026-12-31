#include <utility>
#include <cstdio>
int hh(char*, int); char hh(long, long);
int main(){ std::printf("%d %d\n", (int)sizeof(std::pair<short, decltype(hh(int{}, 1))>), (int)sizeof(decltype(hh(int{},1)))); }
