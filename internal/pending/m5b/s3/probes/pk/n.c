#include <stdio.h>
struct Y;
void f(void) { (void)sizeof(struct __attribute__((packed)) Y *); }
struct Y { char c; int v; };
int main(void) { printf("%d\n", (int)sizeof(struct Y)); }
