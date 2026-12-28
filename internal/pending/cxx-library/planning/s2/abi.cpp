#include <string>
#include <vector>
#include <map>
#include <cstdio>
int main() { std::printf("string %zu vector %zu map %zu\n", sizeof(std::string), sizeof(std::vector<int>), sizeof(std::map<int, int>)); }
