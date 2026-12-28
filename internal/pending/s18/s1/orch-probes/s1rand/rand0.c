#include <stdlib.h>
enum neg { A = -1, B = 0 };
enum neg rand(void);
#include <stdio.h>
int main(void) { enum neg r = rand(); printf("%d\n", (int)r); return r <= 0 ? 0 : 1; }
