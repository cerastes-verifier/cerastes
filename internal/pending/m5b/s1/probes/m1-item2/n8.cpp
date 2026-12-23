#include <cerastes.h>
int f() [[cerastes::ensures(r, r == 2)]];
int f() { using T = char[({ int r = 1; CERASTES_GHOST(r = 2); r; })]; return (int) sizeof(T); }
