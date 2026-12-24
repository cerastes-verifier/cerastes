#include <stdio.h>
#include <string.h>
char *stpcpy(int x) { (void)x; return 0; }
char buf[64];
__attribute__((noinline)) char *join(const char *p, const char *q) { sprintf(buf, "%s", p); strcpy(buf, p); strcat(buf, q); return buf; }
int main(void) { join("ab", "cd"); printf("%s (abcd is right)\n", buf); return strcmp(buf, "abcd") == 0 ? 0 : 1; }
