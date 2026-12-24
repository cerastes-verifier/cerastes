#include <cstdio>
#include <cstdlib>
struct Box { int *p; void refill(); };
int *where(); void use(Box *o);
void Box::refill() { free(p); p = where(); }
int main() { Box b{nullptr}; use(&b); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
