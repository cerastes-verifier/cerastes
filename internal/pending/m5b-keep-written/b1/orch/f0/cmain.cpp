#include <string>
#include <cstdio>
int g = 1, h = 2;
static int* p = (sizeof(std::string) == 24) ? &g : &h;
int main() { std::printf("p is %s\n", p == &g ? "&g" : "&h"); }
