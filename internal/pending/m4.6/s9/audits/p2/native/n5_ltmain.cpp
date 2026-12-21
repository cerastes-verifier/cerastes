#include <cstdio>
bool lt(char *r, char *e);
int main() { char b[2]; std::printf("null < b+2: %d\n", (int)lt(nullptr, b + 2)); }
