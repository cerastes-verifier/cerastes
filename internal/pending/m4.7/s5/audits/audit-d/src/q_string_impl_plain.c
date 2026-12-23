#include <cerastes.h>
#include <string.h>

int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) { return s[0] == 'a'; }
int call(int (*f)(const char *)) { return f != NULL; }
int main(void) { return call(len); }
