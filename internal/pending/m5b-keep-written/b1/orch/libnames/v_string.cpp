#include <cerastes.h>
#include <string>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
unsigned long f() CERASTES_ENSURES(r, r == 7) { char b[sizeof(XSTR(LC_ALL))]; return sizeof(b); }
int main() { return (int)f(); }
